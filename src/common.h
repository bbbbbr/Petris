// common.h

#ifndef COMMON_H
#define COMMON_H

#define ARRAY_LEN(A)  sizeof(A) / sizeof(A[0])

// Debug/etc settings

// #define DEBUG_SKIP_INTRO

// #define DEBUG_PRESS_CASIO_B_TO_FADE_NEXT

#define TILE_NUM_0  0u

enum GAME_STATES {
    GAME_INTRO_INIT = 0,
    GAME_INTRO,
    GAME_OPTIONS_INIT,
    GAME_OPTIONS,
    GAME_BOARD_INIT,
    GAME_READY_TO_START,
    GAME_START,
    GAME_PLAYING,
    GAME_ENDED,
    GAME_OVER_SCREEN,
    GAME_OVER_WAITEXIT,
    GAME_HIGHSCORES_INIT,
    GAME_HIGHSCORES,
    CREDITS_SCREEN_INIT,
    CREDITS_SCREEN,

    SFX_EDITOR_INIT,
    SFX_EDITOR,
    SOUND_TEST_INIT,
    SOUND_TEST,
};

#define SHARED_4BPP_TRANSP_TILE_ID_START 0u  // First tile
#define SHARED_4BPP_TRANSP_TILE_COUNT    1u
extern const uint16_t shared_4bpp_transparent_tile[32];

extern uint16_t game_state;
extern uint16_t vbl_count;

void * memcpy(void * dest, const void * src, size_t count);

#endif