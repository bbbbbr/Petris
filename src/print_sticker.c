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
#include "screen_capture.h"


// static bool print_confirm_dialog(void)

// static bool print_message_dialog(...)
// Map codes to strings
// Print as BG? or OAM? -> leaning toward BG
// - BG: would need a get_bkg_tiles(), and it would be under some sprites maybe (hide all sprites)
// - For sprites: might need a new solid font, how to handle ordering and priority?

// TODO: printing
// - Confirmation message before printing (Yes/No)
// - Handle and display error codes
void print_screen(void) {
    // Always capture the screen first, it's fast
    uint16_t * p_print_buf = capture_screen();

    // if (print_confirm_dialog()) {
        // Query sticker cartridge status
        // Display error message if failed and exit
        // 
        uint8_t status = bios_print15bpp(p_print_buf, 1); // TODO: What is the bool second param for?
        // Display message for result
    // }
}
