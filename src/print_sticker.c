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
#include "gfx.h"
#include "input.h"

#include "print_sticker.h"

#include "gfx_print.h"
#include "screen_capture.h"

#include "popup_dialog.h"


// These are all in 8x8 tile units
#define CONFIRM_W            (popup_dialog_PX_WIDTH / TILE_WIDTH_8x8)
#define CONFIRM_H            (popup_dialog_PX_HEIGHT / TILE_HEIGHT_8x8)
#define CONFIRM_X            ((DEVICE_SCREEN_WIDTH  - CONFIRM_W) / 2u)
#define CONFIRM_Y            ((DEVICE_SCREEN_HEIGHT - CONFIRM_H) / 2u)
#define CONFIRM_MSG_X        (CONFIRM_X + 3u)
#define CONFIRM_MSG_Y        (CONFIRM_Y + (1u * FONT_8x16_TILE_HEIGHT))
#define CONFIRM_CURSOR_X     (CONFIRM_MSG_X + 1u)
#define CONFIRM_CURSOR_Y     (CONFIRM_MSG_Y + (3u * FONT_8x16_TILE_HEIGHT))

#define PRINTING_MSG_X       (CONFIRM_X + 2u)
#define PRINTING_MSG_Y       (CONFIRM_Y + (1u * FONT_8x16_TILE_HEIGHT))
#define RESULT_MSG_X         (CONFIRM_MSG_X)
#define RESULT_MSG_Y         (PRINTING_MSG_X + (1u * FONT_8x16_TILE_HEIGHT))

#define PRINT_STATUS_OK              (0u)
#define PRINT_STATUS_NO_STICKER_CART (2u)
// Meaning of other return status codes not known

static uint16_t saved_bg_tiles[DEVICE_SCREEN_WIDTH * DEVICE_SCREEN_HEIGHT];
static uint16_t saved_vdp_layer_ctrl;
static uint16_t saved_vdp_screen_priority;
static uint16_t saved_scroll_x;
static uint16_t saved_scroll_y;


static void confirm_dialog_update_yes_no_selection(bool is_yes);
static bool print_confirm_dialog(void);
static bool print_result_dialog(uint8_t status);
static void print_screen_init(void);
static void print_screen_cleanup(void);


// Redraws current Yes / No selector
static void confirm_dialog_update_yes_no_selection(bool is_yes) {
    if (is_yes) {
        PRINTXY(CONFIRM_CURSOR_X, CONFIRM_CURSOR_Y, "->\n  ", 0);
    } else {
        PRINTXY(CONFIRM_CURSOR_X, CONFIRM_CURSOR_Y, "  \n->", 0);
    }
}


// Asks user if they want to print
static bool confirm_dialog(void) {

    bool do_print = true;

    fill_bkg_rect(CONFIRM_X, CONFIRM_Y, CONFIRM_W, CONFIRM_H, SHARED_4BPP_TRANSP_TILE_ID_START);
    PRINTXY(CONFIRM_MSG_X, CONFIRM_MSG_Y,
            "print screen\n"
            "to sticker? \n"
            "\n"
            "    Yes\n"
            "    No", 0);

    confirm_dialog_update_yes_no_selection(do_print);

    while (1) {
        vsync();
        UPDATE_KEYS();

        if (KEYS_TICKED(J_UP | J_DOWN)) {
            do_print = !do_print;
            confirm_dialog_update_yes_no_selection(do_print);
        }
        else if (KEYS_TICKED(J_A | J_B)) {
            // User pressed button to apply their selection
            return (do_print);
        }
    }
}


// Displays the status result from trying to print
static bool print_result_dialog(uint8_t status) {

    switch(status) {
        case PRINT_STATUS_OK:              PRINT(" Success!\n\n",0);                       break;
        case PRINT_STATUS_NO_STICKER_CART: PRINT(" Error: Sticker\n Cart Missing!\n\n",0); break;
        default:                           PRINT(" Error: Failed!\n\n",0);                 break;
    }

    PRINT("Press any key",0);
    waitpadup_lowcpu(J_ALL);
    waitpadticked_lowcpu(J_ANY);
}


static void print_screen_init(void) {

    // Note: Relies on game having the 8x16 font tiles and palette preloaded

    // Save some VDP settings then hide all sprites and reset scroll
    saved_vdp_layer_ctrl      = VDP.LAYER_CTRL;
    saved_vdp_screen_priority = VDP.SCREENPRIO;
    saved_scroll_x            = VDP.BG_SCROLL[BG0_SCROLL_X];
    saved_scroll_y            = VDP.BG_SCROLL[BG0_SCROLL_Y];

    HIDE_SPRITES;
    VDP.BG_SCROLL[BG0_SCROLL_X] = 0u;
    VDP.BG_SCROLL[BG0_SCROLL_Y] = 0u;

    // Save the background tile layer before drawing the UI over it
    set_bkg_tilemap_base_address(BG0_MAP_START());
    set_bkg_tiles_target_screen_a_or_b(LAYER_SCREEN_A);
    get_bkg_tiles(0u, 0u, DEVICE_SCREEN_WIDTH, DEVICE_SCREEN_HEIGHT, saved_bg_tiles);
    fill_bkg_rect(0u, 0u, DEVICE_SCREEN_WIDTH, DEVICE_SCREEN_HEIGHT, SHARED_4BPP_TRANSP_TILE_ID_START);


    // Draw dialog on Bitmap Layer 0 under Tilemap BG0

    // Load bitmap at the very end of the bitmap map to avoid conflicts with clouds/etc
    uint16_t bm_y_start = DEVICE_BITMAP_4BPP_BUFFER_PX_HEIGHT - popup_dialog_PX_HEIGHT;

    VDP.BM_SCREENX[BM0] = CONFIRM_X * TILE_WIDTH_8x8;
    VDP.BM_SCREENY[BM0] = CONFIRM_Y * TILE_HEIGHT_8x8;

    // BM0 height is clipped to the height of the source bitmap and scrolled down to where it starts/is loaded
    VDP.BM_HEIGHT[BM0]  = popup_dialog_PX_HEIGHT - 1u; // -1 because BM_HEIGHT actually works as END_Y, not height;
    VDP.BM_SCROLLY[BM0] = bm_y_start;
    load_bitmap_4bpp(0, bm_y_start, popup_dialog_PX_WIDTH, popup_dialog_PX_HEIGHT, popup_dialog);
    set_bkg_4bpp_palette(PAL_ASSIGN_BM_0, 1, popup_dialog_palette);  // 1 Palette (only 4 colors in palette, but allow it to overrun to 16)

    // Move to BG0 on top of BM0, turn on BM0 and turn off BM2/3 (clouds)
    VDP.SCREENPRIO |= PRIORITY_BG0_B;
    VDP.LAYER_CTRL |= LAYER_ENABLE_BM0;
    VDP.LAYER_CTRL &= ~(LAYER_ENABLE_BM2 | LAYER_ENABLE_BM3);
}


static void print_screen_cleanup(void) {

    // Restore background tile layer and vdp sprite, scroll settings
    set_bkg_tilemap_base_address(BG0_MAP_START());
    set_bkg_tiles_target_screen_a_or_b(LAYER_SCREEN_A);
    set_bkg_tiles(0u, 0u, DEVICE_SCREEN_WIDTH, DEVICE_SCREEN_HEIGHT, saved_bg_tiles);

    VDP.LAYER_CTRL              = saved_vdp_layer_ctrl;  // Restore also turns of BM0
    VDP.SCREENPRIO              = saved_vdp_screen_priority;
    VDP.BG_SCROLL[BG0_SCROLL_X] = saved_scroll_x;
    VDP.BG_SCROLL[BG0_SCROLL_Y] = saved_scroll_y;
}


void print_screen(void) {

    // Always capture the screen first, it's fast
    uint16_t * p_print_buf = capture_screen();

    print_screen_init();

    if (confirm_dialog()) {
        fill_bkg_rect(CONFIRM_X, CONFIRM_Y, CONFIRM_W, CONFIRM_H, SHARED_4BPP_TRANSP_TILE_ID_START);
        PRINTXY(PRINTING_MSG_X, PRINTING_MSG_Y, "Printing...\n",0);

        volatile uint8_t status = bios_print15bpp(p_print_buf, 1); // TODO: What is the bool second param for?
        print_result_dialog(status);
    }

    // Update input to prevent game from using confirm button press on return
    waitpadup_lowcpu(J_ALL);
    print_screen_cleanup();
}


void waitpadticked_lowcpu_with_printscreen(uint8_t button_mask) {

    while (true) {

        vsync(); // yield CPU
        UPDATE_KEYS();
        if (KEY_TICKED(button_mask)) break;
        if (KEYS_TICKED(J_ANY) == PRINTSCREEN_BUTTON_LOOPY_A) print_screen();
    };

    // Prevent passing through any key ticked
    // event that may have just happened
    UPDATE_KEYS();
}
