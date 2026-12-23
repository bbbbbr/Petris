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

#include "game_board.h"
#include "game_board_gfx.h"

#include "common.h"
#include "options.h"

#include "fade.h"
#include "gfx.h"

#include "game_board_pet_borders.h"

#include "pet_border_frog_out.h"
#include "pet_border_axelotl_out.h"
#include "pet_border_bear_out.h"
#include "pet_border_cat_out.h"
#include "pet_border_dog_out.h"
#include "pet_border_fish_out.h"
#include "pet_border_snake_out.h"
// #include "pet_border_snake_dark_out.h"


const palette_color_t pet_border_fade_to_silhouette[16] = {
    // White (looked too harsh and was distracting in how much delta it had vs background)
    //
    // RGB8(  0,  0,  0), RGB8(255,255,255), RGB8(255,255,255), RGB8(255,255,255),
    // RGB8(255,255,255), RGB8(255,255,255), RGB8(255,255,255), RGB8(255,255,255),
    // RGB8(255,255,255), RGB8(255,255,255), RGB8(255,255,255), RGB8(255,255,255),
    // RGB8(255,255,255), RGB8(255,255,255), RGB8(255,255,255), RGB8(255,255,255),

    // Same for black as white
    // RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0),
    // RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0),
    // RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0),
    // RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0), RGB8(  0,  0,  0),

    // Dark med grey, seems alright
    RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64),
    RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64),
    RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64),
    RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64), RGB8(  64, 64, 64),
};

typedef struct pet_border_t {
    const palette_color_t * palettes;
    const uint16_t          tile_count;
    const uint16_t        * tiles;
    const uint16_t          tiles_width;
    const uint16_t          tiles_height;
    const uint16_t        * map;
    const uint8_t           alpha_order;
} pet_border_t;


#define PET_BORDER_ENTRY(name, alpha_id)    .palettes     = name ## _palettes,     \
                                            .tile_count   = name ## _TILE_COUNT,   \
                                            .tiles        = name ## _tiles,        \
                                            .tiles_width  = name ## _TILES_WIDTH,  \
                                            .tiles_height = name ## _TILES_HEIGHT, \
                                            .map          = name ## _map,          \
                                            .alpha_order  = alpha_id

// These are intended to line up with background palettes (fade_sky_pals[]) and options (option_pet_border_entries)
const pet_border_t pet_borders[] = {
    { PET_BORDER_ENTRY(pet_border_frog_out,    OPTION_PET_BORDER_FROG)    },
    { PET_BORDER_ENTRY(pet_border_snake_out,   OPTION_PET_BORDER_SNAKE)   },
    { PET_BORDER_ENTRY(pet_border_dog_out,     OPTION_PET_BORDER_DOG)     },
    { PET_BORDER_ENTRY(pet_border_bear_out,    OPTION_PET_BORDER_BEAR)    },
    { PET_BORDER_ENTRY(pet_border_axelotl_out, OPTION_PET_BORDER_AXELOTL) },
    { PET_BORDER_ENTRY(pet_border_cat_out,     OPTION_PET_BORDER_CAT)     },
    // { PET_BORDER_ENTRY(pet_border_snake_dark_out) },
    { PET_BORDER_ENTRY(pet_border_fish_out,    OPTION_PET_BORDER_FISH)    },
};

#define PET_BORDER_COUNT        (ARRAY_LEN(pet_borders))  // Should match and align with FADE_SKY_PALS_COUNT
#define PET_BORDER_ID_MAX       (PET_BORDER_COUNT - 1u)
#define PET_BORDER_PAL_SZ       1u  // Only 1 palette slot available for pet borders

uint16_t pet_border_base_tile_id;
uint8_t pet_border_id_current = PET_BORDER_ID_DEFAULT;

static uint16_t saved_game_board_tiles[BRD_WIDTH * BRD_HEIGHT];


void pet_border_load(uint8_t border_id, uint16_t load_delay, uint16_t base_tile_id);


void pet_border_load(uint8_t border_id, uint16_t load_delay, uint16_t base_tile_id) {

    // Save game board (since it's on the same layer and gets drawn over
    uint16_t saved_target_subpal = get_bkg_tiles_target_subpal();
    get_bkg_tiles(BRD_ST_X, BRD_ST_Y, BRD_WIDTH, BRD_HEIGHT, saved_game_board_tiles);

    set_bkg_tilemap_base_address(BG0_MAP_START());
    set_bkg_tiles_target_subpal(REL_PAL_BORDER_BG0_2);

    // Only fade to white when doing a transition with delays
    if (load_delay != PET_BORDER_LOAD_NO_TRANSITION) {        
        set_fade_target_4bpp_palette(ABS_PAL_BORDER_BG0_2, PET_BORDER_PAL_SZ, pet_border_fade_to_silhouette);
        palette_fade_start(FADE_TO_TARGET);
        palette_fade_wait_completed();
        // Wait a moment so that change doesn't feel as jarring
        delay(300);
    }

    set_bkg_4bpp_data(base_tile_id, pet_borders[border_id].tile_count, pet_borders[border_id].tiles);

    set_bkg_based_tiles(GAME_BOARD_BORDER_START_X, GAME_BOARD_BORDER_START_Y,
                        pet_borders[border_id].tiles_width, pet_borders[border_id].tiles_height, pet_borders[border_id].map, base_tile_id);

    // Restore to default palette target for subsequent writes and redraw board
    set_bkg_tiles_target_subpal(PAL_0);
    set_bkg_tiles(BRD_ST_X, BRD_ST_Y, BRD_WIDTH, BRD_HEIGHT, saved_game_board_tiles);

    // Update fade target to actual border palette, but don't fade yet, caller will handle fade
    set_fade_target_4bpp_palette(ABS_PAL_BORDER_BG0_2, PET_BORDER_PAL_SZ, pet_borders[border_id].palettes);
    // palette_fade_start(FADE_TO_TARGET);

    // Currently unused right now,
    // but might be used for tile allocation in board gfx
    // setup if tile count becomes constant across all borders
    //
    // base_tile_id += pet_border_frog_out_TILE_COUNT;
    // return base_tile_id;
}


void pet_border_load_first(uint16_t base_tile_id) {

    pet_border_base_tile_id = base_tile_id;
    pet_border_id_current = PET_BORDER_ID_DEFAULT;

    // Retrieve specific border if user set it in options
    // (translates alpha order to level increment order)
    if (game_options.pet_border != OPTION_PET_BORDER_LEVEL_INCREMENT) {
        for (uint8_t id; id < PET_BORDER_COUNT; id++) {
            if (pet_borders[id].alpha_order == game_options.pet_border) {
                pet_border_id_current = id;
            }
        }
    }

    pet_border_load(pet_border_id_current, PET_BORDER_LOAD_NO_TRANSITION, pet_border_base_tile_id);
}


void pet_border_load_next(void) {

    // Increment, wrap around at end
    pet_border_id_current++;
    if (pet_border_id_current > PET_BORDER_ID_MAX) pet_border_id_current = PET_BORDER_ID_DEFAULT;
    
    pet_border_load(pet_border_id_current, PET_BORDER_LOAD_WITH_TRANSITION, pet_border_base_tile_id);
}
