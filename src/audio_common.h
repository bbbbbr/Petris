// audio_common.h

#include "sound.h"


#define PLAY_SOUND_CODE_ACTIVATED     PlayFx(CHANNEL_1, 60, 0x55, 0x80, 0xF7, 0x02, 0x86);

#define PLAY_SOUND_GAME_OVER          PlayFx(CHANNEL_4, 30, 0x26, 0x35, 0xF2, 0xC0); \
                                      PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF2, 0xC1, 0x86); \
                                      delay(175); \
                                      PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF2, 0x5D, 0x86); \
                                      delay(195); \
                                      PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF2, 0xF9, 0x85); \
                                      delay(215); \
                                      PlayFx(CHANNEL_1, 30, 0x4D, 0x94, 0xF5, 0x95, 0x85);



#define PLAY_SOUND_LEVEL_UP           PlayFx(CHANNEL_1, 30, 0x76, 0x86, 0xF3, 0xE3, 0x86)


#define PLAY_SOUND_TILE_CLEAR_NORMAL  PlayFx(CHANNEL_1, 30, 0x76, 0xC3, 0xF3, 0x40, 0x87)
#define PLAY_SOUND_TILE_CLEAR_BONUS   PlayFx(CHANNEL_1, 30, 0x76, 0xC3, 0xF3, 0x80, 0x87)
#define PLAY_SOUND_TILE_CLEAR_SPECIAL PlayFx(CHANNEL_1, 30, 0x1C, 0x81, 0xF1, 0x73, 0x86) // PlayFx(CHANNEL_1, 30, 0x45, 0xC3, 0x53, 0x00, 0x87);
#define PLAY_SOUND_TILE_CLEAR_BOMB    PlayFx(CHANNEL_1, 30, 0x1C, 0x81, 0xF1, 0x73, 0x86)



// Loopy : 0x0a (Piano2), note 0x60 // +++ nice little cursor tick (wood block?) <-- maybe rotate too? tiny bit piercing
#define PLAY_SOUND_PRINT_CHAR         PlayFx(CHANNEL_1, 0,  0x20, 0x81, 0xF3, 0x59, 0x86)

// Loopy : 0x0a (Piano2), note 0x60 // +++ nice little cursor tick (wood block?) <-- maybe rotate too? tiny bit piercing
// Loopy : 0x0a (Piano2), note 0x50 // + more of an instrument collection in various bits
// Loopy : 0x06 (jazzo 1), note 0x39/0x3A // quiet though
// Loopy : 0x16 (harps 4), note 0x4F/0x4E // more instrumenting than others
// Loopy : 0x20 (marimba 2), note 0x44    //   ++
// Loopy : 0x20 (marimba 2), note 0x4E    //   ++
// Loopy : 0x23 (xylophone), note 0x33/3E/44    //   ++
// Loopy : 0x62 (compu game), note 0x41/42/*44*/45    //   +++ short and boopy
// Loopy : 0x62 (compu game), note 0x53    //   +++ short and plinky
#define PLAY_SOUND_OPTION_CURSOR_MOVE PlayFx(CHANNEL_1, 30, 0x24, 0x80, 0xF4, 0x94, 0x86)

// Loopy : 0x20 (marimba 2), note 0x2e //  quiet though
// Loopy : 0x20 (marimba 2), note 0x39 // +
// Loopy : 0x53 (elec bass 2), note 0x5D // ++ kind of plucky and short
// Loopy : 0x62 (compu game), note 0x4D/4E    //   ++ short and plinky
    // combo
        // Loopy : 0x0a (Piano2), note 0x3B // +++ warm and bleepy more of an instrument collection in various bits
        // Loopy : 0x0a (Piano2), note 0x60 // +++ nice little cursor tick (wood block?) <-- maybe rotate too? tiny bit piercing
#define PLAY_SOUND_PIECE_ROTATE       PlayFx(CHANNEL_1, 30, 0x24, 0x80, 0xF4, 0x94, 0x86)

// Loopy : 0x07 (synthbass1), note 0x37/8/9 // quiet though                 <-- Lower notes may be good for music bass lone                      
// Loopy : 0x20 (marimba 2), note 0x25/6/7 //
// Loopy : 0x27 (percussion), note 0x60    // +
// Loopy : 0x27 (percussion), note 0x26/5  // ++ (bass drum)
// Loopy : 0x50 (wood bass 1), note 0x2F   // +
// Loopy : 0x58 (bass vib), note 0x24      // + a little echoey
#define PLAY_SOUND_PIECE_LANDED       PlayFx(CHANNEL_1, 30, 0x1C, 0x81, 0xF1, 0x73, 0x86)

// Loopy : 0x1E (marimba1), note 0x4d // 
// Loopy : 0x53 (elec bass 2), note 0x5D // ++ kind of plucky and short
#define PLAY_SOUND_PIECE_MOVE         PlayFx(CHANNEL_1, 30, 0x74, 0x80, 0xF2, 0xA6, 0x86)

// Loopy : 0x2A (mute guitar), note 0x58 // - (high plink, but kind of grating)
#define PLAY_SOUND_SQUEEK             PlayFx(CHANNEL_1, 30, 0x15, 0x80, 0x57, 0x02, 0x86)

// Loopy : 0x27 (percussion), note 2b // +++ (no idea what, but it sounds great, kind of SHREDDY!)
// Loopy : 0x2A (mute guitar), note 0x29/B // ++ (low crushy sound)
#define PLAY_SOUND_CRUNCH_UP          PlayFx(CHANNEL_4, 60, 0x3F, 0xF2, 0x7C, 0x80)


// NOT SURE WHAT FOR BUT MAYBE USEFUL
//

// Loopy : 0x0a (Piano2), note 0x38 // + warm and bleepy more of an instrument collection in various bits
// Loopy : 0x0a (Piano2), note 0x42 // + warm and bleepy more of an instrument collection in various bits

// Loopy : 0x22 (music box), note 0x39 // +

// Loopy : 0x2C (harp), note 0x37 // + (kind of cleanish base line)
// Loopy : 0x2C (koto), note 0x29 // + (kind of cleanish base line, but echoey)
// Loopy : 0x2F (banjo), note 0x25 // ++ (kind of cleanish base and higher, but a bit synthy)
// Loopy : 0x2F (banjo), note 0x40 // ++ (short plinkish, med note)
// Loopy : 0x2F (banjo), note 0x5a0 // ++ (short clean high note)


// Loopy : 0x27 (percussion), note 0x24/25 // ++ (bass drum)
// Loopy : 0x27 (percussion), note 0x27/28 // ++ (low snare?)
// Loopy : 0x27 (percussion), note 0x2b // +++ (no idea what, but it sounds great, kind of SHREDDY!)
// Loopy : 0x27 (percussion), note 0x2D // ++ (high hat)
// Loopy : 0x27 (percussion), note 0x31 // + (symbols)
// Loopy : 0x27 (percussion), note 0x34 // ++ (richer symbols)
// Loopy : 0x27 (percussion), note 0x44 // + (kettle)
// Loopy : 0x27 (percussion), note 0x51 // + (shake)