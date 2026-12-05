// Copyright 2026 (c) bbbbbr
//
// This software is licensed under:
//
// For the purposes of this project "Share Alike" shall also include
// distribution of the source code and any changes to it.
//
// CC-BY-NC-SA: Attribution Non-Commercial Share Alike Creative Commons
// Attribution-NonCommercial-ShareAlike 4.0 International License
// See: http://creativecommons.org/licenses/by-nc-sa/4.0/


#include <gbdk/platform.h>

#include <stdint.h>
#include <stdbool.h>

#include "common.h"

    #include "input.h"
    #include "gfx_print.h"

#define SCREEN_CAPTURE_LINE_SZ_U16      (DEVICE_SCREEN_PX_WIDTH)
#define SCREEN_CAPTURE_BUF_SZ_U16      (DEVICE_SCREEN_PX_WIDTH * DEVICE_SCREEN_PX_HEIGHT) // 112K bytes!

// TODO: Why does capture fail to trigger on scanline 223? Using 222 as the max instead works
//
// Process cycles through: trigger -> capture -> irq -> dma save buffer -> retrigger
//
// Based on testing stepping by 4 scanline seems to be the
// spacing needed by the current irq handler to successfully
// capture the "next" line without missing timing and having
// to wait until the next frame. Every 3rd wasn't quite enough.
//
// Using 4 reduced capture time from ~4 seconds to less than 0.5.
//
// Step by 4 scanlines at a time
// Start -> 0 .. 4 .. 220 (4 * 55)     -> (wrap to start w/ offset)
//       -> 1 .. 5 .. 221 (1 + 4 * 55) -> (wrap to start w/ offset)
//       -> 2 .. 6 .. 222 (2 + 4 * 55) -> (wrap to start w/ offset)
//       -> 3 .. 7 .. 219 (3 + 4 * 54) -> done
#define CAP_SCANLINE_START         0u
#define CAP_SCANLINE_MAX           ((DEVICE_SCREEN_PX_HEIGHT) - 2u) // (224 - 2) = 222 is max scanline that capture seems to work for (not 223 for unclear reasons)
#define CAP_SCANLINE_WRAP          (CAP_SCANLINE_MAX)               // Wrap if > this amount
#define CAP_SCANLINE_INCREMENT     4u
#define CAP_SCANLINE_LAST_START    (CAP_SCANLINE_INCREMENT - 1u)    // Starting value (offset from 0) for the last capture pass
// Below is the scanline to stop data collection on
// Calculation is: range size for last pass, get whole int value of range / step size, re-multiply by that, then add the starting offset -> last value
#define CAP_SCANLINE_LAST          ((((CAP_SCANLINE_MAX - CAP_SCANLINE_LAST_START) / CAP_SCANLINE_INCREMENT) * CAP_SCANLINE_INCREMENT)  + CAP_SCANLINE_LAST_START)
#define CAP_SCANLINE_PTR_INCREMENT (CAP_SCANLINE_INCREMENT * SCREEN_CAPTURE_LINE_SZ_U16)

#define VDP_IRQ2_SET_TRIGGER_TO_VIDEO_LINE_CAPTURE() (VDP.IRQ0_NMI_CTRL = (VDP.IRQ0_NMI_CTRL & ~IRQ2_SRC_MASK) | IRQ2_SRC_CAPTURE_DONE)

static volatile bool       capture_is_active;
static volatile uint8_t    capture_cur_scanline;
static volatile uint16_t * capture_cur_dest_ptr;
static uint16_t            screen_cap_rgb555_buf[(SCREEN_CAPTURE_BUF_SZ_U16)];


// Note: Copying out of the line-capture buffer does not seem to require safe VRAM access timing
void irq2_video_line_capture_done_event_handler(void) {

    // Copy from line-capture buffer into current line of screen cap buffer and set up for next capture
    DMA1_U16_MEMCOPY_AND_WAIT_DONE((uint32_t)capture_cur_dest_ptr, (uint32_t)VDP.CAPTURE_DATA, SCREEN_CAPTURE_LINE_SZ_U16);

    if (capture_cur_scanline == CAP_SCANLINE_LAST) {
        // Signal that capture is done and exit without re-triggering
        capture_is_active = false;
        return;
    }
    else {
        capture_cur_scanline += CAP_SCANLINE_INCREMENT;
                
        if (capture_cur_scanline > CAP_SCANLINE_WRAP) {
            // Wrap to start of next set (i.e. start next at 1, then 2, etc)
            // The remainder yields the current pass offset (and start), adding 1 moves to the next
            capture_cur_scanline = (capture_cur_scanline % CAP_SCANLINE_INCREMENT) + 1u;
            capture_cur_dest_ptr = screen_cap_rgb555_buf + (SCREEN_CAPTURE_LINE_SZ_U16 * (uint32_t)capture_cur_scanline);
        } else {
            // No wrap, so advance to next (by step size) scanline in dest buffer
            capture_cur_dest_ptr += CAP_SCANLINE_PTR_INCREMENT;
        }
    }

    // Trigger next capture for the line 2 after the last captured one
    VDP.CAPTURE_CTRL = CAPTURE_MODE_OUTPUT_15BPP | (capture_cur_scanline & CAPTURE_YLINE_MASK);
    VDP.TRIGGER |= TRIGGER_CAPTURE;
}


// Performs a capture of the screen image in fully blended rgb555 output.
// The result is stored into screen_cap_rgb555_buf (a 256 x 224 x rgb555(u16) buffer)
//
// Returns pointer to rgb555 image buffer when capture is completed
//
// NOTE: On hardware if irq0 hblank is running (at least at current priority) the capture will never complete (on some emus it will stop irq0)
uint16_t * capture_screen(void) {

    // Start capture on scanline 0 pointing to the start of the capture buffer
    capture_is_active    = true;
    capture_cur_scanline = CAP_SCANLINE_START;
    capture_cur_dest_ptr = screen_cap_rgb555_buf;


    add_irq2(irq2_video_line_capture_done_event_handler);
    VDP_IRQ2_SET_TRIGGER_TO_VIDEO_LINE_CAPTURE();
    enable_interrupt_irq2_trigger();

    // Trigger first capture to start process and wait for all lines to complete
    VDP.CAPTURE_CTRL = CAPTURE_MODE_OUTPUT_15BPP | (capture_cur_scanline & CAPTURE_YLINE_MASK);    
    VDP.TRIGGER |= TRIGGER_CAPTURE;

    while (capture_is_active) {
        // This breaks out of the loop if the emulator hangs on capture, but
        // there's not a capture failed signal wired up yet to indicate that.
        //
        // vsync();
        // UPDATE_KEYS();
        // if (KEYS_TICKED(J_ANY)) break;

        // Debug, print last captured line number
        // print_num_u16(0,0, (uint16_t)capture_cur_scanline, STR_DIGIT_LEN_3);
    }
    // Debug, print last captured line number
    // print_num_u16(0,0, (uint16_t)capture_cur_scanline, STR_DIGIT_LEN_3);

    // Turn off capture interrupts
    disable_interrupt_irq2_trigger();
    remove_irq2(irq2_video_line_capture_done_event_handler);

    return screen_cap_rgb555_buf;
}
