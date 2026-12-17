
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

// options_screen.c

#include <gbdk/platform.h>
#include <gbdk/metasprites.h>

#include <stdint.h>
#include <stdbool.h>

#include "gfx.h"
#include "gfx_print.h"
#include "input.h"

#include "sound.h"
#include "audio_common.h"

#include "common.h"
#include "fade.h"

#include "game_piece_data.h" // For cursor

#include "intro_screen.h"      // For intro screen exit cleanup
#include "intro_screen_out.h"  // For determining where to start loading font tiles
#include "pet_and_special_tiles_out.h"


#define TILE_LOAD_OFFSET_FONT_VRAM_ABS          (intro_screen_out_TILE_COUNT + SHARED_4BPP_TRANSP_TILE_COUNT)
#define TILE_LOAD_OFFSET_CURSOR_SPRITE (OBJ_TILEGROUP_BASE_512)

#define PET_DOG_HEAD       ((GP_PET_DOG << GP_PET_UPSHIFT) | (GP_SEG_HEAD << GP_SEG_UPSHIFT))
#define SPR_TILE_CURSOR    (PET_DOG_HEAD)  // Tile ID is offset from the Base automatically in hardware

#define SPR_OPTIONS_CURSOR 0 // Cursor is sprite "0"

#define OPTION_MENU_Y_START 8u
#define OPTION_MENU_X_START ((DEVICE_SCREEN_WIDTH - 16u) / 2)     // 16 is about max width of option name + text
#define OPTION_CURSOR_X_OFS (-10u)

#define CURSOR_UPDATE_MASK 0x03 // Only update cursor once every 8 frames
#define CURSOR_BITSHIFT    3
#define CURSOR_LUT_MASK    0x07 << CURSOR_BITSHIFT // 8 offset entries in the LUT

#define PRINT_PAL_VALUE      (PRINT_PAL_TILE_YELLOW)
#define PRINT_PAL_HIGHLIGHT  (PRINT_PAL_TILE_PINK)
#define PRINT_PAL_TITLE      (PRINT_PAL_TILE_YELLOW)

#define C_YELLOW (PRINT_PAL_TILE_YELLOW)
#define C_GREY   (PRINT_PAL_TILE_GREY)

static const uint8_t spr_cursor_offset[] = {0,1,2,3,3,2,1,0};


// TODO: fold this into the options menu array?
enum option_menu_entries {
    OPTION_MENU_SFX = 0,
    // OPTION_MENU_MUSIC,
    OPTION_MENU_EXIT,

    OPTION_MENU_MIN = OPTION_MENU_SFX,
    OPTION_MENU_MAX = OPTION_MENU_EXIT,

    OPTION_MENU_DEFAULT = OPTION_MENU_SFX
};

#define OPT_NO_SETTINGS (0)
#define IS_NUMERIC_VAL  (NULL)

#define ARRAY_MIN()       (0)
#define ARRAY_MAX(array)  (ARRAY_LEN(array) - 1)

#define OPTION_NUM_NONE (0)


typedef struct opt_item {

    uint16_t       menu_x;      // X position of option menu entry
    uint16_t       menu_y;      // Y position of option menu entry
    int            color;       // Color used for label
    const char *   label;       // Option name

    uint8_t         opt_min; // Size of option values array
    uint8_t         opt_max; // Size of option values array
    const char * * p_text_arr;  // Array of option text strings / values
    uint8_t *       p_curval;    // Pointer to (extern) option variable

} option_item;

uint8_t selected_sfx;

#define MENU_Y(n) (OPTION_MENU_Y_START + (n))
#define MENU_X(n) (OPTION_MENU_X_START + (n))

// See above for meaning of each element
static option_item options[] = {
        
        // { MENU_X(0), MENU_Y( 4), C_GREY, "MUSIC:",  ARRAY_MIN(),   loopy_game_sfx_sz,              IS_NUMERIC_VAL,      &selected_sfx},
        { MENU_X(4), MENU_Y(3), C_GREY, "SFX:",  ARRAY_MIN(),        /* have to set at runtime */ 0,  IS_NUMERIC_VAL, &selected_sfx},
        { MENU_X(4), MENU_Y(6), C_GREY, "EXIT ", OPT_NO_SETTINGS, OPT_NO_SETTINGS,             NULL,  NULL},     
    };

static int8_t options_menu_index = OPTION_MENU_DEFAULT;


static void sound_test_draw_all_menu_items(void);
static void sound_test_cursor_update(int8_t);
static void sound_test_setting_update(int8_t);
static void sound_test_setting_draw(int8_t);
static void sound_test_draw(void);
static void sound_test_exit_cleanup(void);
static void sound_test_cursor_animate(void);


// Redraw all menu entries
static void sound_test_draw_all_menu_items(void) {

    PRINT_PAL(PRINT_PAL_TITLE);
    PRINTXY(MENU_X(0), MENU_Y(0), "-- SOUND TEST --", 0);

    for (int c = OPTION_MENU_MIN; c <= OPTION_MENU_MAX; c++) {  // TODO
        sound_test_setting_draw(c);
    }
}


// Update which option is currenrlt selected
static void sound_test_cursor_update(int8_t dir) {

/*
    // No cursor move sound in sfx editor!
    //
    if (dir != 0)
        PLAY_SOUND_OPTION_CURSOR_MOVE;
*/
    // Update menu selection
    options_menu_index += dir;

    // Handle wraparound
    if (options_menu_index < OPTION_MENU_MIN) {
        options_menu_index = OPTION_MENU_MAX;
    }
    else if (options_menu_index > OPTION_MENU_MAX) {
        options_menu_index = OPTION_MENU_MIN;
    }

    // Note: Moving the menu cursor sprite is turned off here.
    //       Instead it gets updated in the main options screen handler
}



// Update the currently selected option's value
static void sound_test_setting_update(int8_t dir) {

    const option_item * p_opt = &options[options_menu_index];

    int16_t cur_value = *p_opt->p_curval;

    // Only update entries that have settings
    if (p_opt->opt_max > OPT_NO_SETTINGS) {

        // Update setting
        cur_value += dir;

        // Handle Min/Max, wrap around at range ends
        if      (cur_value < p_opt->opt_min) { cur_value = p_opt->opt_max; }
        else if (cur_value > p_opt->opt_max) { cur_value = p_opt->opt_min; }

        *p_opt->p_curval = (uint8_t)cur_value;

        sound_test_setting_draw(options_menu_index);
    }
}


// Print an option's name and current value
static void sound_test_setting_draw(int8_t option_id) {

    const option_item * p_opt = &options[option_id];

    // Display option Titles using a different color (except Start)
    PRINT_PAL(p_opt->color);

    // Print option Title
    // (they have trailing spaces)
    PRINTXY(p_opt->menu_x,
            p_opt->menu_y,
            p_opt->label, 0);

    // Restore default palette
    PRINT_PAL(PRINT_PAL_VALUE);

    // Next print the current setting value, using the
    // print cursor at the end of the previous print
    //
    // Don't print current settings for "non-variable entries" menu entry
    if (p_opt->opt_max > OPT_NO_SETTINGS) {

        // Always print the numeric value
        PRINT_HEX_U8( *(p_opt->p_curval) );

        // Then string if present
        if (p_opt->p_text_arr != IS_NUMERIC_VAL) {
            PRINT(" ", 0);
            PRINT(p_opt->p_text_arr[ *(p_opt->p_curval) ], 0);
        }
    }
}


static void sound_test_sprites_init(void) {

    // Use a pet tile as a cursor, so load the pet tiles into the chosen tile obj area
    set_bkg_tiles_target_screen_a_or_b(LAYER_SCREEN_A);
    set_bkg_4bpp_data(TILE_LOAD_OFFSET_CURSOR_SPRITE, pet_and_special_tiles_out_TILE_COUNT, pet_and_special_tiles_out_tiles);
    set_fade_target_4bpp_palette(PAL_ASSIGN_OBJ_0, pet_and_special_tiles_out_PALETTE_COUNT, pet_and_special_tiles_out_palettes);

    set_sprite_tile(SPR_OPTIONS_CURSOR, SPR_TILE_CURSOR);
    set_sprite_prop(SPR_OPTIONS_CURSOR, S_8x8 | S_FLIPX | S_PAL0);

    SHOW_SPRITES;
}


static void sound_test_exit_cleanup(void) {

    palette_fade_start(FADE_TO_BLACK);
    palette_fade_wait_completed();

    HIDE_SPRITES;  // TODO

    // TODO: Fill BG0 tilemap with empty tiles
    hide_sprites_range(0, MAX_HARDWARE_SPRITES);

    // Clear BG0 (where the text is printed)
    fill_bkg_rect(0, 0, DEVICE_SCREEN_BUFFER_WIDTH, DEVICE_SCREEN_BUFFER_HEIGHT, SHARED_4BPP_TRANSP_TILE_ID_START);
    VDP.BG_SCROLL[BG0_SCROLL_Y] = 0;
}


// Assumes and relies on "intro_screen" (title) having run and initialized
void sound_test_init(void) {

    // Handle required intro screen cleanup since it won't have been called
    intro_screen_cleanup();

    // Rely on Title screen graphics loading for Background image and Font tiles / drawing setup
    load_8x16_font_tiles(TILE_LOAD_OFFSET_FONT_VRAM_ABS, 0u);  // No use of sprite printing, OAM tile load start is a shim

    // SHOW_BKG;

    selected_sfx = SFX_MIN;
    options[OPTION_MENU_SFX].opt_max = loopy_game_sfx_sz - 1u;

    options_menu_index = OPTION_MENU_DEFAULT;

    load_8x16_font_tilemap_palettes();

    // sound_test_title_draw();  // obsolete
    sound_test_draw_all_menu_items();

    // // Reveal sprite last since other screen setup/drawing is slow
    sound_test_sprites_init();
    sound_test_cursor_update(0);
    palette_fade_start(FADE_TO_TARGET);
}


static void sound_test_cursor_animate(void) {
    // Update cursor every N frames
    if ((sys_time & CURSOR_UPDATE_MASK) == CURSOR_UPDATE_MASK) {
        // Animate the cursor with a mild bounce
        // Indent if it's one of the fixed/control menu items
        uint8_t cursor_x = (options[options_menu_index].menu_x * TILE_WIDTH_8x8) + OPTION_CURSOR_X_OFS;
        move_sprite(SPR_OPTIONS_CURSOR,
                    cursor_x,
                    (((options[options_menu_index].menu_y) * TILE_WIDTH_8x8) + 4)  // + 2 is sprite vs bg offset
                    + spr_cursor_offset[(sys_time & CURSOR_LUT_MASK) >> CURSOR_BITSHIFT] - 2);
    }
}


void sound_test_handle(void) {

    // Cursor Updates
    if (KEY_TICKED(J_UP)) {

        sound_test_cursor_update(-1);
    }
    else if (KEY_TICKED(J_DOWN)) {

        sound_test_cursor_update(1);
    }

    // Change value of current option
    else if (KEY_TICKED(J_LEFT)) {

        sound_test_setting_update(-1);
    }
    else if (KEY_TICKED(J_RIGHT)) {

        sound_test_setting_update(1);
    }

    else if (KEY_TICKED(J_A)) {
        if (options_menu_index == OPTION_MENU_EXIT) {
            sound_test_exit_cleanup();
            game_state = GAME_INTRO_INIT;
        }
        else sound_test_setting_update(10);
    }
    else if (KEY_TICKED(J_B)) {
        sound_test_setting_update(-10);
    }
    else if (KEY_TICKED(J_START)) {
        if (options_menu_index == OPTION_MENU_EXIT) {
            sound_test_exit_cleanup();
            game_state = GAME_INTRO_INIT;
        }
        else loopy_play_sfx(selected_sfx);
    }

    // Go back to Intro Screen
    else if (KEY_TICKED(J_X)) {

        sound_test_exit_cleanup();
        game_state = GAME_INTRO_INIT;
    }

    sound_test_cursor_animate();
}
