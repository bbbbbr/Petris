// audio_common.h

#ifndef _AUDIO_COMMON_H
#define _AUDIO_COMMON_H

#include "sound.h"

// IMPORTANT: Must be kept in sync with loopy_game_sfx_tracklist (audio_common.c)
enum LOOPY_GAME_SFX_TRACKLIST {
    SFX_OFF,
    SFX_01,
    SFX_TOOT,           // + clear piece (meh)
    SFX_BASS_DRUM_HIT,
    SFX_KETTLE_BASS,
    SFX_05,            // + clear piece (meh)
    SFX_06,            // + clear piece (meh)
    SFX_07,
    SFX_08,
    SFX_09,
    SFX_10,
    SFX_11,           // ++ clear piece (ok I guess)
    SFX_12,           // ++ clear piece bonus (ok I guess)
    SFX_13,
    SFX_14,
    SFX_15,
    SFX_16,
    SFX_17,
    SFX_18,
    SFX_19,
    SFX_20,
    SFX_21,
    SFX_22,
    SFX_23,
    SFX_24,
    SFX_25,
    SFX_26,
    SFX_27,  // good crash
    SFX_28,
    SFX_29,
    SFX_30,
    SFX_31,
    SFX_32,
    SFX_33,
    SFX_34,
    SFX_35,
    SFX_36,
    SFX_37,
    SFX_38,
    SFX_39,
    SFX_40,
    SFX_41,
    SFX_42,
    SFX_43,
    SFX_44,
    SFX_45,
    SFX_46,
    SFX_47,
    SFX_48,
    SFX_49,
    SFX_50,
    SFX_51,
    SFX_52,


    SFX_MIN = SFX_OFF,
    SFX_MAX = SFX_52,

    // Named assignments
    SFX_PRINT_TICK         = SFX_42,
    SFX_MENU_CURSOR_MOVE   = SFX_01,
    SFX_MENU_VALUE_CHANGE  = SFX_19,
    SFX_ROTATE             = SFX_18,
    SFX_PIECE_LANDED       = SFX_KETTLE_BASS,

    SFX_GAME_OVER_1          = SFX_49, // SFX_10,
    SFX_GAME_OVER_2          = SFX_50,
    SFX_GAME_OVER_3          = SFX_51,
    SFX_GAME_OVER_4          = SFX_52,

    SFX_LEVEL_UP_1          = SFX_45, // SFX_10,
    SFX_LEVEL_UP_2          = SFX_46,
    SFX_LEVEL_UP_3          = SFX_47,
    SFX_LEVEL_UP_4          = SFX_48,

    SFX_CODE_ACTIVATED     = SFX_25,
    SFX_CRUNCH_UP          = SFX_27,
    SFX_TILE_CLEAR_NORMAL  = SFX_43,
    SFX_TILE_CLEAR_BONUS   = SFX_44,
    SFX_TILE_CLEAR_SPECIAL = SFX_06,
    SFX_TILE_CLEAR_BOMB    = SFX_35,
    SFX_SQUEEK             = SFX_07,
    SFX_SCORE_ENTER_MOVE   = SFX_MENU_CURSOR_MOVE,
    SFX_SCORE_ENTER_CHANGE = SFX_MENU_VALUE_CHANGE,

};


extern const char * const loopy_game_sfx_tracklist[];
extern const uint8_t loopy_game_sfx_sz;


// #define PLAY_SOUND_CODE_ACTIVATED     PlayFx(CHANNEL_1, 60, 0x55, 0x80, 0xF7, 0x02, 0x86);
#define PLAY_SOUND_CODE_ACTIVATED     loopy_play_sfx(SFX_CODE_ACTIVATED);

// TODO: Sound: Maybe make this a music track instead, since delay method is blocking with game over animation
// TODO: Better Game Over and Level Up sounds

// #define PLAY_SOUND_GAME_OVER          PlayFx(CHANNEL_4, 30, 0x26, 0x35, 0xF2, 0xC0); \
//                                       PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF2, 0xC1, 0x86); \
//                                       delay(175); \
//                                       PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF2, 0x5D, 0x86); \
//                                       delay(195); \
//                                       PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF2, 0xF9, 0x85); \
//                                       delay(215); \
//                                       PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF5, 0x95, 0x85);
#define PLAY_SOUND_GAME_OVER          loopy_play_sfx(SFX_GAME_OVER_1); \
                                      delay(230); \
                                      loopy_play_sfx(SFX_GAME_OVER_2); \
                                      delay(230); \
                                      loopy_play_sfx(SFX_GAME_OVER_3); \
                                      delay(260); \
                                      loopy_play_sfx(SFX_GAME_OVER_4); \
                                      delay(750);



// #define PLAY_SOUND_LEVEL_UP           PlayFx(CHANNEL_1, 30, 0x76, 0x86, 0xF3, 0xE3, 0x86)
// #define PLAY_SOUND_LEVEL_UP           loopy_play_sfx(SFX_LEVEL_UP_); \
//                                       delay(215); \
//                                       loopy_play_sfx(SFX_LEVEL_UP_); \
//                                       delay(215); \
//                                       loopy_play_sfx(SFX_LEVEL_UP_);
// TODO: Sound: Maybe make this a music track instead                                      
// #define PLAY_SOUND_LEVEL_UP           loopy_play_sfx(SFX_LEVEL_UP_1); \
//                                       delay(500); \
//                                       loopy_play_sfx(SFX_LEVEL_UP_2); \
//                                       delay(175); \
//                                       loopy_play_sfx(SFX_LEVEL_UP_3); \
//                                       delay(175); \
//                                       loopy_play_sfx(SFX_LEVEL_UP_4); \
//                                       delay(415);
#define PLAY_SOUND_LEVEL_UP           loopy_play_sfx(SFX_LEVEL_UP_2); \
                                      delay(175); \
                                      loopy_play_sfx(SFX_LEVEL_UP_3); \
                                      delay(175); \
                                      loopy_play_sfx(SFX_LEVEL_UP_4); \
                                      delay(415);


// #define PLAY_SOUND_TILE_CLEAR_NORMAL  PlayFx(CHANNEL_1, 30, 0x76, 0xC3, 0xF3, 0x40, 0x87)
// #define PLAY_SOUND_TILE_CLEAR_BONUS   PlayFx(CHANNEL_1, 30, 0x76, 0xC3, 0xF3, 0x80, 0x87)
// #define PLAY_SOUND_TILE_CLEAR_SPECIAL PlayFx(CHANNEL_1, 30, 0x1C, 0x81, 0xF1, 0x73, 0x86) // PlayFx(CHANNEL_1, 30, 0x45, 0xC3, 0x53, 0x00, 0x87);
// #define PLAY_SOUND_TILE_CLEAR_BOMB    PlayFx(CHANNEL_1, 30, 0x1C, 0x81, 0xF1, 0x73, 0x86)
#define PLAY_SOUND_TILE_CLEAR_NORMAL   loopy_play_sfx(SFX_TILE_CLEAR_NORMAL)
#define PLAY_SOUND_TILE_CLEAR_BONUS    loopy_play_sfx(SFX_TILE_CLEAR_BONUS)
#define PLAY_SOUND_TILE_CLEAR_SPECIAL  loopy_play_sfx(SFX_TILE_CLEAR_SPECIAL);

#define PLAY_SOUND_TILE_CLEAR_BOMB     loopy_play_sfx(SFX_TILE_CLEAR_BOMB);



// #define PLAY_SOUND_PRINT_CHAR         PlayFx(CHANNEL_1, 0,  0x20, 0x81, 0xF3, 0x59, 0x86)
#define PLAY_SOUND_PRINT_CHAR          loopy_play_sfx(SFX_PRINT_TICK)

// #define PLAY_SOUND_OPTION_CURSOR_MOVE PlayFx(CHANNEL_1, 30, 0x24, 0x80, 0xF4, 0x94, 0x86)
#define PLAY_SOUND_OPTION_CURSOR_MOVE  loopy_play_sfx(SFX_MENU_CURSOR_MOVE)
#define PLAY_SOUND_OPTION_VALUE_CHANGE loopy_play_sfx(SFX_MENU_VALUE_CHANGE)


// #define PLAY_SOUND_PIECE_ROTATE       PlayFx(CHANNEL_1, 30, 0x24, 0x80, 0xF4, 0x94, 0x86)
#define PLAY_SOUND_PIECE_ROTATE        loopy_play_sfx(SFX_ROTATE)

// #define PLAY_SOUND_PIECE_LANDED       PlayFx(CHANNEL_1, 30, 0x1C, 0x81, 0xF1, 0x73, 0x86)
// #define PLAY_SOUND_PIECE_LANDED       loopy_play_sfx(SFX_BASS_DRUM_HIT)
#define PLAY_SOUND_PIECE_LANDED        loopy_play_sfx(SFX_PIECE_LANDED)

// #define PLAY_SOUND_PIECE_MOVE         PlayFx(CHANNEL_1, 30, 0x74, 0x80, 0xF2, 0xA6, 0x86)  // Not active in GBC version, was intrusive

// #define PLAY_SOUND_SQUEEK             PlayFx(CHANNEL_1, 30, 0x15, 0x80, 0x57, 0x02, 0x86)
#define PLAY_SOUND_SQUEEK              loopy_play_sfx(SFX_SQUEEK);

// #define PLAY_SOUND_CRUNCH_UP          PlayFx(CHANNEL_4, 60, 0x3F, 0xF2, 0x7C, 0x80)
#define PLAY_SOUND_CRUNCH_UP           loopy_play_sfx(SFX_CRUNCH_UP);

// #define PLAY_SOUND_SQUEEK             PlayFx(CHANNEL_1, 30, 0x15, 0x80, 0x57, 0x02, 0x86)
#define PLAY_SOUND_SCORE_ENTER_MOVE    loopy_play_sfx(SFX_SCORE_ENTER_MOVE)
#define PLAY_SOUND_SCORE_ENTER_CHANGE  loopy_play_sfx(SFX_SCORE_ENTER_CHANGE)



#endif // _AUDIO_COMMON_H