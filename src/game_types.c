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

// game_types.c

#include <gbdk/platform.h>
#include <stdint.h>
#include <stdbool.h>

#include "audio_common.h"
#include "gfx.h"
#include "gfx_print.h"
#include "fade2pal.h"

#include "game_board.h"
#include "game_board_gfx.h"
#include "game_board_pet_borders.h"
#include "gameplay.h"

#include "player_info.h"
#include "player_hinting.h"

#include "options.h"

#include "game_types.h"


uint8_t game_type_cleanup_tail_count = 0;
uint8_t game_type_long_pet_required_size = 0;


void game_types_init(void) {

    game_type_cleanup_tail_count = 0;
    game_type_long_pet_required_size = 0;
}


void game_types_handle_level_transition(void) {

    // Handle level transition

    // Minimal transition for marathon long play mode
    if (game_options.type == OPTION_GAME_TYPE_MARATHON) {

        // Update level indicator
        level_show();

        PLAY_SOUND_LEVEL_UP;

        // Do a color palette fade every N levels
        if ((player_level % LEVEL_CHANGE_PAL_AND_BORDER_INTERVAL) == 0) {
            if (game_options.pet_border == OPTION_PET_BORDER_LEVEL_INCREMENT) {
                pet_border_load_next(); // Must be before fade start since it queues a palette change
            }
            fade2pal_start_next();
            // palette_fade_wait_completed();
        }
    } else {

        // Implied:
        // if ((game_options.type == OPTION_GAME_TYPE_LEVEL_UP) ||
        //     (game_options.type == OPTION_GAME_TYPE_CRUNCH_UP) ||
        //     (game_options.type == OPTION_GAME_TYPE_PET_CLEANUP) ||
        //     (game_options.type == OPTION_GAME_TYPE_LONG_PET)) {

        // NOTE: The specific sequence in here is important for user experience

        HIDE_SPRITES;

        // Remove player pet length hinting sprites
        hinting_petlength_reset();

        board_hide_all(BRD_CLR_DELAY_CLEAR_MED);

        PRINTXY(MSG_LEVEL_UP_X, MSG_LEVEL_UP_Y, MSG_LEVEL_UP_CTEXT,0);

        // Update level indicator before populating the board
        level_show();

        PLAY_SOUND_LEVEL_UP;

        // Do a color palette fade and pet border change every N levels
        if ((player_level % LEVEL_CHANGE_PAL_AND_BORDER_INTERVAL) == 0) {
            if (game_options.pet_border == OPTION_PET_BORDER_LEVEL_INCREMENT) {
                pet_border_load_next(); // Must be before fade start since it queues a palette change
            }
            fade2pal_start_next();
            // palette_fade_wait_completed();
        }

        // Show preview of upcoming piece so player has time to check it out
        // Wait one frame (vbl) after the update so there is time for the player
        // piece sprite location to be updated before re-showing the sprites.
        gameplay_prepare_piece();
        vsync();
        SHOW_SPRITES;

        // Flash a get ready message to the player
        board_flash_message(MSG_LEVEL_UP_X, MSG_LEVEL_UP_Y,
                            MSG_LEVEL_UP_TEXT, MSG_LEVEL_UP_CTEXT,
                            MSG_LEVEL_UP_REPEAT);

        gameplay_prepare_board();
    }
}



// Calculate how many tails to add to the board based on current level
uint8_t game_type_pet_cleanup_get_tail_count(void) {

    uint8_t num_pets;

    num_pets = (player_level / 2) + GAME_TYPE_PET_CLEANUP_TAIL_COUNT_MIN;

    if (num_pets > GAME_TYPE_PET_CLEANUP_TAIL_COUNT_MAX) {
        num_pets = GAME_TYPE_PET_CLEANUP_TAIL_COUNT_MAX;
    }

    return num_pets;
}

uint16_t game_types_marathon_levup_crunch_get_level_numpets_required(void) {

    uint16_t level_numpets_required = (PLAYER_PETS_PER_LEVEL * player_level);

    if (level_numpets_required > GAME_TYPE_MARTHON_LEVUP_CRUNCH_LEVEL_NUMPETS_REQUIRED_MAX) {
        level_numpets_required = GAME_TYPE_MARTHON_LEVUP_CRUNCH_LEVEL_NUMPETS_REQUIRED_MAX;
    }

    return level_numpets_required;
}


// Keeps track of how many tail pieces have been added to the board.
// That value gets decremented. Once zero level is complete (in tail cleanup mode)
void game_type_pet_cleanup_increment_tail_count(void) {

    if (game_options.type == OPTION_GAME_TYPE_PET_CLEANUP) {
        if (game_type_cleanup_tail_count < 255) {
            game_type_cleanup_tail_count++;
        }

        // See player_info_display()
        print_num_u16(DISPLAY_NUMPETS_CLEANUP_X, DISPLAY_NUMPETS_Y, (uint16_t)game_type_cleanup_tail_count, STR_DIGIT_LEN_2);
    }
}




// Log removal of tail pieces from the board.
// Once zero level is complete (in tail cleanup mode)
void game_type_pet_cleanup_decrement_tail_count(void) {

    if (game_options.type == OPTION_GAME_TYPE_PET_CLEANUP) {

        if (game_type_cleanup_tail_count > 0) {
            game_type_cleanup_tail_count--;
        }

        if (game_type_cleanup_tail_count == 0) {
            // Don't increment the level now since it's
            // in the middle of clearing pieces off the baord
            level_increment_enqueue = true;
        }
    }
}



// Calculate length of pet required to complete level, based on current player level
void game_type_long_pet_set_pet_size(uint8_t player_level) {

    game_type_long_pet_required_size = player_level + GAME_TYPE_PET_LONG_PET_SIZE_MIN;

    if (game_type_long_pet_required_size > GAME_TYPE_PET_LONG_PET_SIZE_MAX) {
        game_type_long_pet_required_size = GAME_TYPE_PET_LONG_PET_SIZE_MAX;
    }

    // Display required Pet Size
    // See player_info_display()
    print_num_u16(DISPLAY_NUMPETS_LONGPET_X, DISPLAY_NUMPETS_LONGPET_Y, (uint16_t)game_type_long_pet_required_size, STR_DIGIT_LEN_2);
}



// Check to see whether the size requirement has been met in
// long pet mode. If so, flag the level as complete
void game_type_long_pet_check_size(uint8_t tile_count) {

    if (tile_count >= game_type_long_pet_required_size) {
        // Don't increment the level now since it's
        // in the middle of clearing pieces off the baord
        level_increment_enqueue = true;
    }
}
