// player_info.h


#ifndef PLAYER_INFO_H
#define PLAYER_INFO_H


#define GAME_SPEED_LAUNCH_DELAY_FRAMES         6 // 1/10 of a second (60/10) in practice its n+1 frames due to the state machine lag
#define GAME_SPEED_LAUNCH_DELAY_RESET          0
// https://tetris.wiki/ARE
// ARE, also called entry delay, appearance delay, or spawn delay, is the period of time between the lockdown of one tetromino and the appearance of the next tetromino.

#define GAME_SPEED_DROP_FRAME_COUNTER_RESET    0
// #define GAME_SPEED_FRAMES_PER_DROP_DEFAULT  6 // 12 //30 // 15 // 60 frames per second default speed

#define TEXT_HEIGHT_ROWS_8x16     2u
#define TEXT_GROUP_Y_SPACING      (TEXT_HEIGHT_ROWS_8x16 + 1u)


#define DISPLAY_LEVEL_X         2u
#define DISPLAY_LEVEL_Y_LABEL   3u
#define DISPLAY_LEVEL_Y         (DISPLAY_LEVEL_Y_LABEL + TEXT_HEIGHT_ROWS_8x16)
#define DISPLAY_LEVEL_READOUT_X (DISPLAY_LEVEL_X + 2u)

#define DISPLAY_DIFF_X          2u
#define DISPLAY_DIFF_Y          (DISPLAY_LEVEL_Y)

#define DISPLAY_SCORE_X         2u
#define DISPLAY_SCORE_Y_LABEL   (DISPLAY_LEVEL_Y + TEXT_GROUP_Y_SPACING)
#define DISPLAY_SCORE_Y         (DISPLAY_SCORE_Y_LABEL + TEXT_HEIGHT_ROWS_8x16)

#define DISPLAY_NEXT_PIECE_TEXT_X       2u
#define DISPLAY_NEXT_PIECE_TEXT_Y_LABEL (DISPLAY_SCORE_Y + TEXT_GROUP_Y_SPACING)
#define DISPLAY_NEXT_PIECE_TEXT_Y       (DISPLAY_NEXT_PIECE_TEXT_Y_LABEL)

    #define GAME_PIECE_NEXT_PREVIEW_BG_X (DISPLAY_NEXT_PIECE_TEXT_X + 5u) // Offset N tiles from start of label to skip past text
    #define GAME_PIECE_NEXT_PREVIEW_BG_Y (DISPLAY_NEXT_PIECE_TEXT_Y)

    #define GAME_PIECE_NEXT_PREVIEW_X    ((GAME_PIECE_NEXT_PREVIEW_BG_X) * 8u)
    #define GAME_PIECE_NEXT_PREVIEW_Y    (((GAME_PIECE_NEXT_PREVIEW_BG_Y) * 8u) + 2u) // Trailing + amount is to fudge sprite and text visual alignment 

#define DISPLAY_NUMPETS_X_LABEL          1u
#define DISPLAY_NUMPETS_CLEANUP_X_LABEL  0u  // Bump left to make extra room for longer word and space between label and 2 digit readout
#define DISPLAY_NUMPETS_Y_LABEL          (DISPLAY_NEXT_PIECE_TEXT_Y + TEXT_GROUP_Y_SPACING - 1u) // Less line spacing on this row
#define DISPLAY_NUMPETS_X                4u
#define DISPLAY_NUMPETS_LONGPET_X        (6u)
#define DISPLAY_NUMPETS_CLEANUP_X        (6u)
#define DISPLAY_NUMPETS_LEVUP_CRUNCH_X   (6u)
#define DISPLAY_NUMPETS_MARATHON_X       (4u)
#define DISPLAY_NUMPETS_Y                (DISPLAY_NUMPETS_Y_LABEL)  // Same line as 
#define DISPLAY_NUMPETS_LONGPET_Y        (DISPLAY_NUMPETS_Y_LABEL + TEXT_HEIGHT_ROWS_8x16)  // One full line  below
#define DISPLAY_NUMPETS_MARATHON_Y       (DISPLAY_NUMPETS_Y_LABEL + TEXT_HEIGHT_ROWS_8x16)  // One full line  below

#define DISPLAY_NUMTILES_X 1
#define DISPLAY_NUMTILES_Y 16

// #define SCORE_SCALE_FACTOR 4 //10
#define SCORE_RESET        0
#define SCORE_MAX          0xFFFF
#define SCORE_LEVEL_FACTOR_SHIFT 2
#define SCORE_LENGTH_FACTOR_SHIFT 2
#define PLAYER_LEVEL_RESET    1
#define PLAYER_LEVEL_MAX      999
#define PLAYER_NUMTILES_RESET 0
#define PLAYER_NUMPETS_RESET  0
#define PLAYER_NUMPETS_MAX    9999u
#define PLAYER_NUMPIECES_RESET 0
#define PLAYER_NUMPIECES_MAX   0xFFFF

// Transition to a new palette every N levels
#define LEVEL_CHANGE_PAL_AND_BORDER_INTERVAL  5 // Every 5 levels

// #define PLAYER_TILES_PER_LEVEL  20 // 25
#define PLAYER_PETS_PER_LEVEL   20 // 10

extern uint16_t player_numtiles;
extern uint16_t player_numpets;

extern uint16_t player_score;
extern uint16_t player_level;
extern uint16_t player_numpieces;
extern bool level_increment_enqueue;


void score_and_level_update(uint16_t num_tiles);
void score_reset(void);

void level_check_update(void);
void level_increment(void);
void level_counters_reset(void);
void level_show(void);

void player_info_display(void);
void player_info_newgame_reset(void);

#endif // PLAYER_INFO_H

