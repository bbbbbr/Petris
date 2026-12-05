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

// gameplay.c

#include <gbdk/platform.h>
#include <gbdk/metasprites.h>
#include <gbdk/rand.h>
#include <stdint.h>
#include <stdbool.h>

#include "common.h"

#include "audio_common.h"
// #include "gbt_player.h"  // TODO: Audio driver
#include "sound.h"

#include "swaprand.h"

#include "input.h"
#include "gfx.h"
#include "gfx_print.h"
#include "fade.h"
#include "fade2pal.h"

#include "print_sticker.h"

#include "magic_code.h"

#include "player_piece.h"
#include "player_hinting.h"
#include "player_info.h"
#include "player_gfx.h"

#include "options.h"
#include "highscores.h"

#include "game_piece.h"
#include "game_piece_data.h"
#include "game_board.h"
#include "game_board_gfx.h"
#include "game_types.h"
#include "game_stats.h"
#include "gameover_message.h"

#include "gameplay.h"

uint8_t game_speed_drop_frame_counter = GAME_SPEED_DROP_FRAME_COUNTER_RESET;
uint8_t game_speed_frames_per_drop = 0;
uint8_t game_rand_init = 0;
uint16_t game_crunchup_counter = GAME_CRUNCHUP_FRAME_COUNTER_RESET;
uint8_t volatile game_crunchups_enqueued = GAME_CRUNCHUP_NONE;
uint8_t volatile game_shake_enqueued = GAME_CRUNCHUP_SHAKE_RESET;
bool volatile game_is_paused = false;


#define KEY_REPEAT_START               0
#define KEY_REPEAT_DOWN_RELOAD         1
#define KEY_REPEAT_DOWN_THRESHOLD      (KEY_REPEAT_DOWN_RELOAD + 2)
#define KEY_REPEAT_LEFTRIGHT_RELOAD    8
#define KEY_REPEAT_LEFTRIGHT_THRESHOLD (KEY_REPEAT_LEFTRIGHT_RELOAD + 4) //6
bool key_down_repeat_needs_release = false;
bool gameplay_piece_drop_requested = false;
bool gameplay_piece_hard_drop_requested = false;

uint8_t piece_state = PLAYER_START;
uint8_t new_piece_launch_delay = GAME_SPEED_LAUNCH_DELAY_FRAMES;


static void gameplay_gameover_screen_cleanup(void);


void gameplay_drop_speed_update(void) {

    uint8_t level = (uint8_t)player_level;

    // For Long Pet and Pet Cleanup modes the speed
    // increases slower (1/4th) since it could otherwise
    // make higher levels potentially impossible to play
    if ((game_options.type == OPTION_GAME_TYPE_LONG_PET) ||
        (game_options.type == OPTION_GAME_TYPE_PET_CLEANUP)) {

        level >>= 2;
        // Don't go below starting player level
        if (level < PLAYER_LEVEL_RESET)
            level = PLAYER_LEVEL_RESET;
    }

    game_speed_frames_per_drop = options_frames_per_drop_get( level );
}



void gameplay_ended_cleanup(void) {

    player_piece_update_xy(PLAYER_PIECE_HIDE);
    game_piece_next_show(false);
    player_hinting_drop_reset();
    player_hinting_special_reset();
    hinting_petlength_reset();
}


// TODO: Move gameover code to a separate source file
void gameplay_handle_gameover_screen(void) {

    // Make sure scroll X is reset if it was doing any shaking at the moment the game ended
    SCX_REG = 0;
    
    // Stop music, play end game sound and hide all the sprites
    // MusicStop();  // TODO

    // Optional: fancier end game sound
    // (may need to re-enable sound channels after playing it)
    // MusicPlay(falling_asleep_mod, falling_asleep_mod_Data, GBT_LOOP_NO);

    /*
    // Play end game ended sound effect
    if ((link_status == LINK_STATUS_CONNECTED) &&
        (GAMEOVER_MESSAGE_CHK(SPR_YOU_WON_CHARS))) {
        PLAY_SOUND_LEVEL_UP;
    } else {
        PLAY_SOUND_GAME_OVER;
    }*/
    PLAY_SOUND_GAME_OVER;

    // Clean up sprites and some other gfx
    gameplay_ended_cleanup();

    // Display game over message
    gameover_message_animate();

    /*
    // Disconnect link if needed
    if (link_status == LINK_STATUS_CONNECTED) {
        link_reset();
    }
    */

    // Clear game over message after a button press
    waitpadticked_lowcpu_with_printscreen(J_START | J_A | J_B);
    gameover_message_reset();

    // Reset visible sprites, then display stats
    stats_display();

    // Check for and log highscore
    score_rec this_score;
    this_score.score      = player_score;
    this_score.max_level  = player_level;
    this_score.difficulty = game_options.difficulty;
    highscore_new_record_check_and_update(&this_score, game_options.type);
}


static void gameplay_gameover_screen_cleanup(void) {

    // Restore under the board to a solid color
    board_gfx_fill_bg1_under_board(REL_PAL_BACKGROUND_BG1_0, game_board_under_solid_color_15_tile_id);

    // Clear everything on BG0 (game pieces, text printing, etc)
    set_bkg_tilemap_base_address(BG0_MAP_START());
    set_bkg_tiles_target_screen_a_or_b(LAYER_SCREEN_A);
    fill_bkg_rect(0, 0, DEVICE_SCREEN_BUFFER_WIDTH, DEVICE_SCREEN_BUFFER_HEIGHT, SHARED_4BPP_TRANSP_TILE_ID_START);
    SCY_REG = 0;  // Scroll back to default
}


// Idling with the game over stats showing until player presses a button
void gameplay_handle_gameover_screen_idle(void) {

    if (KEY_TICKED(J_START | J_A | J_B)) {
        // Turn sprites off and then fade out
        palette_fade_start(FADE_TO_BLACK);
        palette_fade_wait_completed();

        gameplay_gameover_screen_cleanup();
        HIDE_SPRITES;

        // game_state = GAME_INTRO_INIT;
        game_state = GAME_HIGHSCORES_INIT;
    }
}


// Initialize the random number generator
void random_init(void) {

    /*
    // If not connected in 2 Player Link then
    // use DIV_REG to seed the generator.
    //
    // In 2 Player Link mode, the seed value will
    // have *already* been negotiated over the link
    // (and ultimately sourced from DIV_REG as well)
    if (link_status != LINK_STATUS_CONNECTED) {
        game_rand_init = DIV_REG;
    }
    */
    game_rand_init = sys_time;

    initrand(game_rand_init);

    // Switch to the alternate random number sequence for tail generation
    // Keeps random tail generation from altering game piece sequence
    // Use a slightly different seed for the alternate state
    swaprand();
    initrand(game_rand_init + 1);
    swaprand();  // Restore normal rand state
}


void gameplay_init(void) {

    highscore_is_new_record_clear();
    random_init();

    game_types_init(); // Call before board_gfx_init()

    board_init();
    board_gfx_init();
    fade2pal_init();  // Call this after board_gfx_init() and before fade start so it can override the sprite border color

    hinting_petlength_reset();
    stats_maxpet_reset();

    options_player_settings_apply();

    // Should be called before gameplay_prepare_board() ... -> game_board_fill_random_tails()
    player_info_newgame_reset();

    // vsync to let all changes commit (including shadow oam copy) before starting fade,
    // fixes second aspect of font outline glitch
    vsync();

    // Start the fade-in
    palette_fade_start(FADE_TO_TARGET);

    // Show preview of upcoming piece so player has time to check it out
    gameplay_prepare_piece();
    SHOW_SPRITES;

    // Flash a get ready message to the player  // TODO  -- MAYBE ANIMATED SPRITE BASED MESSAGE INSTEAD, Sine wavey, or rotate in like canyon racer
    if (game_options.type == OPTION_GAME_TYPE_PET_CLEANUP) {

        board_flash_message(MSG_CLEANUP_X, MSG_CLEANUP_Y,
                            MSG_CLEANUP_START_TEXT, MSG_CLEANUP_START_CTEXT,
                            MSG_CLEANUP_START_REPEAT);
    } else if (game_options.type == OPTION_GAME_TYPE_LONG_PET) {

        board_flash_message(MSG_LONG_PET_X, MSG_LONG_PET_Y,
                            MSG_LONG_PET_START_TEXT, MSG_LONG_PET_START_CTEXT,
                            MSG_LONG_PET_START_REPEAT);
    } else if ((game_options.type == OPTION_GAME_TYPE_LEVEL_UP) ||
               (game_options.type == OPTION_GAME_TYPE_CRUNCH_UP)) {

        board_flash_message(MSG_COMPLETE_PET_X, MSG_COMPLETE_PET_Y,
                            MSG_COMPLETE_PET_START_TEXT, MSG_COMPLETE_PET_START_CTEXT,
                            MSG_COMPLETE_PET_START_REPEAT);
    } else {
        // Default Get Ready Message
        board_flash_message(MSG_GET_READY_X, MSG_GET_READY_Y,
                            MSG_GET_READY_TEXT, MSG_GET_READY_CTEXT,
                            MSG_GET_READY_REPEAT);

    }


    gameplay_prepare_board();

    /*
    // Make sure magic code is turned off in 2-player mode to ensure fairness
    if (link_status == LINK_STATUS_CONNECTED) {
        magic_code_reset();
    }
    */


    // Init game state vars
    game_is_paused = false;
    piece_state = PLAYER_START;
    key_down_repeat_needs_release = false;
    gameplay_piece_drop_requested = false;
    gameplay_piece_hard_drop_requested = false;
    game_speed_drop_frame_counter = GAME_SPEED_DROP_FRAME_COUNTER_RESET;
    game_crunchup_counter = GAME_CRUNCHUP_FRAME_COUNTER_RESET;
    game_crunchups_enqueued = GAME_CRUNCHUP_NONE;
    game_shake_enqueued = GAME_CRUNCHUP_SHAKE_RESET;
}


// Called on new game and during transition to new level
// (before gameplay_prepare_board, so piece preview is visible while loading board)
// Should also be called before board Message Flashing
void gameplay_prepare_piece(void) {

    // Generate the very first piece for the board/level
    // Note: On level-up this (intentionally) wipes out
    //       any special piece which might have been queued
    //       by the last pet completed for a level.
    game_piece_next_reset();
    game_piece_next_generate();

    // Hide the player piece initially
    // it will get displayed after PLAYER_NEWPIECE is handled
    // which then calls player_piece_try_reload()
    player_piece_update_xy(PLAYER_PIECE_HIDE);

    // Preview sprite will be displayed before player piece
    // does, so player can preview as board loads. Turn it on now.
    // Note: ALL sprites are still hidden when this is called,
    //       but will be turned on shortly after.
    game_piece_next_show(true);
}


// Called on new game and during transition to new level
void gameplay_prepare_board(void) {

    board_reset();

    // Switch to the alternate random number sequence for tail generation
    // Keeps random tail genetatoin from altering game piece sequence
    swaprand();
    if (game_options.type == OPTION_GAME_TYPE_PET_CLEANUP) {
        // This will (indirectly) auto-increment game_type_cleanup_tail_count
        game_board_fill_random_tails( game_type_pet_cleanup_get_tail_count(),
                                      BRD_MIN_Y_RANDOM_FILL,
                                      BRD_TAIL_ADD_NORMAL);

        // Give the player a brief moment to see the board
        // before gameplay starts. Helpful on higher levels
        // and high difficulty settings
        delay(550);
    } else if (game_options.type == OPTION_GAME_TYPE_CRUNCH_UP) {

            // Generate some random pieces on the bottom row
        game_board_fill_random_tails(GAME_TYPE_CRUNCH_UP_TAIL_COUNT_ADD,
                                     BRD_MAX_Y,
                                     BRD_TAIL_ADD_NORMAL);
    }
    // Switch back to main random number sequence
    swaprand();

    if (game_options.type == OPTION_GAME_TYPE_LONG_PET) {
        // Update length requirement for long pet mode
        game_type_long_pet_set_pet_size( (uint8_t)player_level );
    }
}


void gameplay_handle_pause(void) {

    if (game_options.music != OPTION_MUSIC_OFF) {
        // gbt_pause(1);  // TODO pause music
        // Mute output of all sound since gpt_pause just freezes the sound and holds the current note
        //NR50_REG = 0x00; // Max volume .[2..0] Right Main Vol, .[6..4] Left Main Volume
        // NR51_REG = 0x00; // Turn off all channels (left and right)
    }

    // Hide the game board and player piece (except in long-pet mode)
    // if (game_options.type != OPTION_GAME_TYPE_LONG_PET) {
    //     board_hide_all(BRD_CLR_DELAY_NONE);
    // }

    // These hides are basically a dupe of gameplay_exit_cleanup()
    game_piece_next_show(false);
    player_piece_update_xy(PLAYER_PIECE_HIDE);
    player_hinting_special_show(false);
    player_hinting_drop_show(false);

    #define SPR_PAUSE_MSG_X ((BRD_ST_X + 2u) * 8u)
    #define SPR_PAUSE_MSG_Y ((BRD_ST_Y + 2u) * 8u)

    PRINT_POS(SPR_PAUSE_MSG_X, SPR_PAUSE_MSG_Y);
    uint16_t oam_slot_after_text = print_to_sprites(SPR_PAUSE_START, REL_PAL_FONT_8x16_PINK_OAM_1, "PAUSED");

    // Wait until unpaused by player
    // or unpause send over serial link
    waitpadticked_lowcpu(J_START);

    hide_sprites_range(SPR_PAUSE_START, oam_slot_after_text - 1u);

    // If unpause was triggered by a local button
    // then pause state var will still be paused, so clear it
    if (game_is_paused == true) {
        game_is_paused = false;
    }

    // Redraw the board and player piece
    board_redraw_all();
    player_piece_update_xy(PLAYER_PIECE_SHOW);
    game_piece_next_show(true);

    if (game_options.music != OPTION_MUSIC_OFF) {
        // gbt_pause(0);  // TODO: unpause music
        //NR50_REG = 0x77; // Max volume .[2..0] Right Main Vol, .[6..4] Left Main Volume
        // NR51_REG = 0xFF; // Turn ON all channels (left and right)
    }
}


// Check and apply D-Pad diagonal filtering
void gameplay_handle_input_diagonal_filtering(void) {

    static uint16_t keys_dpad_last_nondiagonal = J_NONE;

    bool diagonal_detected = (KEY_PRESSED(J_UP | J_DOWN) && KEY_PRESSED(J_LEFT | J_RIGHT));

    if (diagonal_detected) {
        // Recycle previous D-Pad input when diagonals are detected
        SET_KEYS( (KEYS() & ~J_DPAD) | keys_dpad_last_nondiagonal );
    } else {
        // If no diagonal is detected then cache the D-Pad state
        // for re-use while diagonals are present.
        // This is going on the theory that the intended direction
        // was the one seen RIGHT BEFORE the diagonal was detected.
        keys_dpad_last_nondiagonal = (KEYS() & J_DPAD);
    }
}


void gameplay_handle_input(void) {

    // Move piece left/right
    if (KEY_PRESSED(J_LEFT)) {
        if (key_repeat_count == KEY_REPEAT_START)
            player_piece_move( -1, 0);
        else if (key_repeat_count >= KEY_REPEAT_LEFTRIGHT_THRESHOLD) {
            player_piece_move( -1, 0);
            RESET_KEY_REPEAT(KEY_REPEAT_LEFTRIGHT_RELOAD);
        }
    }
    else if (KEY_PRESSED(J_RIGHT)) {
        if (key_repeat_count == KEY_REPEAT_START)
            player_piece_move( 1, 0);
        else if (key_repeat_count >= KEY_REPEAT_LEFTRIGHT_THRESHOLD) {
            player_piece_move( 1, 0);
            RESET_KEY_REPEAT(KEY_REPEAT_LEFTRIGHT_RELOAD);
        }
    }


    // Pressing Down Accelerate dropping the current piece
    if (KEY_PRESSED(J_DOWN)) {

        // * Requires down key to be released on a new piece
        //   before key repeat can take effect again.
        //   That protects against accidental down
        //   repeat on a new piece
        // *  Might be handled more gracefully by setting
        //    key_repeat_count = 0 on a new piece instead?
        if (!key_down_repeat_needs_release) {

            if (key_repeat_count == KEY_REPEAT_START) {
                gameplay_piece_drop_requested = true;// Request moving a piece down earlier than tick time

            } else if (key_repeat_count >= KEY_REPEAT_DOWN_THRESHOLD) {
                gameplay_piece_drop_requested = true; // Request moving a piece down earlier than tick time
                RESET_KEY_REPEAT(KEY_REPEAT_DOWN_RELOAD);
            }
        }
    } else {
        key_down_repeat_needs_release = false;  // Clear pending requirement for down key to be released before it can repeat again
    }

    if (KEY_TICKED(J_UP)) {
        if (game_options.hard_drop == OPTION_HARD_DROP_ON) {
            gameplay_piece_hard_drop_requested = true;
        }
    }

    // Rotate piece
    if (KEY_TICKED(J_A | J_RTRIG)) {
        player_piece_rotate_apply(PLAYER_ROT_RIGHT);
    }
    else if (KEY_TICKED(J_B  | J_LTRIG)) {
        player_piece_rotate_apply(PLAYER_ROT_LEFT);
    }

    #ifdef DEBUG_PRESS_CASIO_B_TO_FADE_NEXT
        if (KEY_TICKED(GAMEPAD_BTN_B)) {
            fade2pal_start_next();
        }
    #endif

    // TODO: high-contrast mode is off for now, but could be needed on some CRTs
    /*
    // Pet tile contrast setting can be changed in-game
    // by pressing holding down SELECT and pressing UP
    if (KEY_PRESSED(J_SELECT)) {
        board_gfx_change_pettiles();
    }
    else
    */
    /*
    if (magic_code_state == MAGIC_CODE_STATE_ACTIVATED) {  // TODO: Change handling here to different button
        // Otherwise, if magic code is active then
        // change pet type for current piece
        player_piece_cycle_pet_types();
    }
    */

    // Pause when Start is pressed
    // or if triggered over serial link
    if (KEY_TICKED(J_START) || game_is_paused) {

        // Update paused state. It will be:
        // * false if triggered locally
        // * true if triggered over serial link
        if (game_is_paused == false) {
            // __critical {  // Don't need serial link interrupt protection here on Loopy


                game_is_paused = true;
                /*
                // If 2 Player then send pause
                if (link_status == LINK_STATUS_CONNECTED) {
                     LINK_SEND(LINK_CMD_PAUSE);
                }
                */
            // }
        }

        gameplay_handle_pause();
    }


    // Toggle Pet Length overlay
    if (KEY_TICKED(J_SELECT)) {

        // PET_LENGTH_PREVIEW_ENABLED_FOR_ALL_MODES
        //
        // if (game_options.type == OPTION_GAME_TYPE_LONG_PET) {
            hinting_petlength_turn_on();
        // }
    }

}



void gameplay_update(void) {

    switch (piece_state) {

        case PLAYER_START:
            piece_state = PLAYER_NEWPIECE_PRELAUNCH;
            break;


        case PLAYER_NEWPIECE_PRELAUNCH:
            new_piece_launch_delay = GAME_SPEED_LAUNCH_DELAY_FRAMES;
            piece_state = PLAYER_NEWPIECE_LAUNCH;
            break;


        case PLAYER_NEWPIECE_LAUNCH:
            if (new_piece_launch_delay) {
                new_piece_launch_delay--;
            } else {

                if (player_piece_try_reload()) {
                    // require down key to be released before it can repeat again
                    key_down_repeat_needs_release = true;
                    piece_state = PLAYER_INPLAY;
                } else {
                    // failed to load the piece -> game over
                    game_state = GAME_ENDED;
                }
            }
            break;


        case PLAYER_INPLAY:
            gameplay_handle_input();
            gameplay_gravity_update();
            // Update any flickering hint sprite elements
            // NOTE: This should happen after player_piece_move()
            player_hinting_flicker_update();

            break;


        case PLAYER_PIECE_LANDED:
            PLAY_SOUND_PIECE_LANDED;

            // Sets the piece on the board
            // Then checks for completed pet removal
            player_piece_set_on_board();

            piece_state = PLAYER_NEWPIECE_PRELAUNCH;
            break;
    }

    // == Take care of various timer/counter activity here ==

    // Handle board animation updates
    board_gfx_tail_animate();


    // Handle timeout of Pet Length Overlay if applicable
    if (hinting_petlength_counter) {
        hinting_petlength_counter--;

        if (hinting_petlength_counter == HINT_PET_LENGTH_RESET) {
            hinting_petlength_showhide();
        }
    }


    // This should be called after gameplay_gravity_update
    gameplay_crunchup_update();
}



void gameplay_gravity_update(void) {

    // Move the piece down automatically every N ticks
    game_speed_drop_frame_counter++;

    if ((game_speed_drop_frame_counter >= game_speed_frames_per_drop)
        || (gameplay_piece_drop_requested)
        || (gameplay_piece_hard_drop_requested)) {

        // Reset the counter
        game_speed_drop_frame_counter = GAME_SPEED_DROP_FRAME_COUNTER_RESET;

        // Hard drop forces pieces to land immediately
        if (gameplay_piece_hard_drop_requested) {

            // Move the piece to the last free row
            // then let the code below handle landing the piece
            int8_t drop_amount = (board_find_lowest_open_in_column(player_x, player_y) - player_y);
            player_piece_move( 0, drop_amount);

            gameplay_piece_hard_drop_requested = false;
        }

        // Clear current request to move a piece down earlier than tick time
        // (will get re-enabled next pass if player continues to hold drop key down)
        gameplay_piece_drop_requested = false;

        // Try to move the piece down one tile
        if (player_piece_move( 0, 1) == MOVE_BLOCKED) {

            // Piece landed on board
            piece_state = PLAYER_PIECE_LANDED;
        }
    }
}



void gameplay_crunchup_update(void) {

    // Update crunch-up counter if needed
    if (game_options.type == OPTION_GAME_TYPE_CRUNCH_UP) {

        // Crunch up happens ~once every 10 seconds
        game_crunchup_counter++;

        // Once the threshold is crossed, queue a board shake + crunch-up
        // and reset the counter
        if (game_crunchup_counter >= GAME_CRUNCHUP_FRAME_THRESHOLD) {

            game_crunchup_counter = GAME_CRUNCHUP_FRAME_COUNTER_RESET;

            // Vars may be modified in the SIO isr, protect when making changes
            // __critical {  // Don't need Serial Link interrupt protection on the Loopy
                game_crunchups_enqueued++;
                game_shake_enqueued = GAME_CRUNCHUP_SHAKE_START;
            // }
        }
    }

    // If board shake has been queued up then play that out
    // until finished, then trigger any pending crunch-ups
    if (game_shake_enqueued) {

        // Vars may be modified in the SIO isr, protect when making changes
        // __critical {  // Don't need Serial Link interrupt protection on the Loopy
            game_shake_enqueued++;

            // Keep shifting the board until it's the last pass,
            // then make sure map is scrolled back to zero
            if (game_shake_enqueued >= GAME_CRUNCHUP_SHAKE_COMPLETE) {
                SCX_REG = 0;
                game_shake_enqueued = GAME_CRUNCHUP_SHAKE_RESET;
            } else {
                SCX_REG = sys_time & 0x03;
            }
        // }

        // If shaking has finished then process the crunch-ups
        if (game_shake_enqueued == GAME_CRUNCHUP_SHAKE_RESET) {
            // Crunch-ups can be triggered by
            // * Elapsed time in game type: OPTION_GAME_TYPE_CRUNCH_UP
            // * 2 Player vs serial link in *ANY GAME TYPE*, sent by the other versus player

            while (game_crunchups_enqueued) {

                // Vars may be modified in the SIO isr, protect when making changes
                // __critical {  // Don't need Serial Link interrupt protection on the Loopy
                    game_crunchups_enqueued--;
                // }

                PLAY_SOUND_CRUNCH_UP;

                // Temporarily switch to alternate random number sequence for
                // tail generation. Keeps random tail generation from altering
                // game piece sequence that may be synced over serial link
                swaprand();
                board_crunch_up();
                swaprand();

                // Scroll pet-length hinting up by 1
                // to keep the overlays in sync with board
                hinting_petlength_scrollup();
            }

            // Redraw pet-length hinting once scroll is complete
            hinting_petlength_refreshxy();
        }
    }
}
