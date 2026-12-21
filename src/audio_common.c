#include <gbdk/platform.h>
#include <gbdk/metasprites.h>

#include <stdint.h>
#include <stdbool.h>


#include "common.h"
#include "sound.h"


#define SFX_CHAN  (MIDI_CH4)

// Note: for a single channel multiple instrument notes can be stacked for a more complex sound (I guess the note-polyphony per channel), for example:
// const uint8_t sfx_x[] = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN + SFX_BYTES_NOTE_ON + SFX_BYTES_NOTE_ON + SFX_BYTES_NOTE_ON ), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PIANO_2,   0x5Au), MIDI_NOTE_ON(SFX_CHAN, 0x54), MIDI_NOTE_ON(SFX_CHAN, 0x37), MIDI_NOTE_ON(SFX_CHAN, 0x24) };

const uint8_t sfx_off[]           = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_NOTE_OFF(SFX_CHAN, 0x60u) };
const uint8_t sfx_01[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_COMPUTER_GAME, 0x41u) };
// Using pitch bend here means adding a reset to all other sfx, maybe better to not
const uint8_t sfx_toot[]          = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_ELEC_BASS_2,   0x60u) }; // ++ kind of plucky and short
// const uint8_t sfx_toot[]          = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN + SFX_BYTES_PER_PITCHBEND), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_ELEC_BASS_2,   0x60u), MIDI_PITCHBEND(SFX_CHAN, 0x7Fu) }; // ++ kind of plucky and short
const uint8_t sfx_bass_drum_hit[] = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x26u) };
const uint8_t sfx_kettle_bass[]   = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x44u) };
const uint8_t sfx_05[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PIANO_2,       0x50u) };
const uint8_t sfx_06[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PIANO_2,       0x42u) };  // higher pitch? or 11?
const uint8_t sfx_07[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PIANO_2,       0x3Cu) };
const uint8_t sfx_08[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PIANO_2,       0x38u) };
const uint8_t sfx_09[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_JAZZ_ORG_1,    0x39u) }; // MEH: Has long aftersound though, maybe not good
const uint8_t sfx_10[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_HARPS_4,       0x4Fu) };
const uint8_t sfx_11[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MARIMBA_2,     0x44u) };
const uint8_t sfx_12[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MARIMBA_2,     0x4Eu) };
const uint8_t sfx_13[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MARIMBA_2,     0x39u) };
const uint8_t sfx_14[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MARIMBA_2,     0x2Eu) };
const uint8_t sfx_15[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MARIMBA_2,     0x25u) };
const uint8_t sfx_16[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_XYLOPHONE,     0x33u) };
const uint8_t sfx_17[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_COMPUTER_GAME, 0x50u) };
const uint8_t sfx_18[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_COMPUTER_GAME, 0x44u) };
const uint8_t sfx_19[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_COMPUTER_GAME, 0x4Cu) };
const uint8_t sfx_20[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_ELEC_BASS_2,   0x5Cu) };
const uint8_t sfx_21[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_SYNTHBASS_1,   0x37u) };
const uint8_t sfx_22[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x60u) };
const uint8_t sfx_23[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_WOOD_BASS_1,   0x2Fu) };
const uint8_t sfx_24[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_BASS_VIB,      0x24u) };
const uint8_t sfx_25[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MARIMBA1,      0x4Du) };
const uint8_t sfx_26[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MUTE_GUITAR,   0x58u) };
const uint8_t sfx_27[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MUTE_GUITAR,   0x29u) };
const uint8_t sfx_28[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x2Bu) };
const uint8_t sfx_29[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_MUSIC_BOX,     0x39u) };
const uint8_t sfx_30[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_HARP,          0x37u) };
const uint8_t sfx_31[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_KOTO,          0x29u) };
const uint8_t sfx_32[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_BANJO,         0x25u) };
const uint8_t sfx_33[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_BANJO,         0x40u) };
const uint8_t sfx_34[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_BANJO,         0x5Au) };
const uint8_t sfx_35[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x27u) };
const uint8_t sfx_36[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x2Du) };
const uint8_t sfx_37[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x31u) };
const uint8_t sfx_38[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x34u) };
const uint8_t sfx_39[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x44u) };
const uint8_t sfx_40[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x51u) };
const uint8_t sfx_41[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x29u) };
const uint8_t sfx_42[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PIANO_2,       0x60u) }; // sfx_tick_high
const uint8_t sfx_43[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x47u) };
const uint8_t sfx_44[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_PERCUSSION,    0x48u) };

const uint8_t sfx_45[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_SYNTHSOUND,    0x47u) }; // level up set
const uint8_t sfx_46[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_SYNTHSOUND,    0x48u) };
const uint8_t sfx_47[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_SYNTHSOUND,    0x49u) };
const uint8_t sfx_48[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_SYNTHSOUND,    0x4Au) };

const uint8_t sfx_49[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_CLAVI_1,       0x4Cu) }; // LOOPY_CLAVI_1 +     48 // game over set   // dist guitar? 18 clavi1?
const uint8_t sfx_50[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_CLAVI_1,       0x4Bu) };
const uint8_t sfx_51[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_CLAVI_1,       0x4Au) };
const uint8_t sfx_52[]            = { MIDI_SEG_HEADER(SFX_BYTES_PER_CHAN), MIDI_INST_AND_NOTE_ON(SFX_CHAN, LOOPY_CLAVI_1,       0x49u) };


// IMPORTANT: Must be kept in sync with LOOPY_GAME_SFX_TRACKLIST (audio_common.h)
const char * const loopy_game_sfx_tracklist[] = {
    sfx_off,
    sfx_01,
    sfx_toot,
    sfx_bass_drum_hit,
    sfx_kettle_bass,
    sfx_05,
    sfx_06,
    sfx_07,
    sfx_08,
    sfx_09,
    sfx_10,
    sfx_11,
    sfx_12,
    sfx_13,
    sfx_14,
    sfx_15,
    sfx_16,
    sfx_17,
    sfx_18,
    sfx_19,
    sfx_20,
    sfx_21,
    sfx_22,
    sfx_23,
    sfx_24,
    sfx_25,
    sfx_26,
    sfx_27,
    sfx_28,
    sfx_29,
    sfx_30,
    sfx_31,
    sfx_32,
    sfx_33,
    sfx_34,
    sfx_35,
    sfx_36,
    sfx_37,
    sfx_38,
    sfx_39,
    sfx_40,
    sfx_41,
    sfx_42,
    sfx_43,
    sfx_44,

    sfx_45,
    sfx_46,
    sfx_47,
    sfx_48,

    sfx_49,
    sfx_50,
    sfx_51,
    sfx_52,
};

const uint8_t loopy_game_sfx_sz = (ARRAY_LEN(loopy_game_sfx_tracklist));


// Notes for above sfx

// Loopy : 0x0a (Piano2), note 0x60 // +++ nice little cursor tick (wood block?) <-- maybe rotate too? tiny bit piercing x
// Loopy : 0x0a (Piano2), note 0x60 // +++ nice little cursor tick (wood block?) <-- maybe rotate too? tiny bit piercing x
// Loopy : 0x0a (Piano2), note 0x50 // + more of an instrument collection in various bits
// Loopy : 0x06 (jazzo 1), note 0x39/0x3A // quiet though
// Loopy : 0x16 (harps 4), note 0x4F/0x4E // more instrumenting than others
// Loopy : 0x20 (marimba 2), note 0x44    //   ++
// Loopy : 0x20 (marimba 2), note 0x4E    //   ++
// Loopy : 0x23 (xylophone), note 0x33/3E/44    //   ++
// Loopy : 0x62 (compu game), note 0x41/42/*44*/45    //   +++ short and boopy
// Loopy : 0x62 (compu game), note 0x53    //   +++ short and plinky
// Loopy : 0x20 (marimba 2), note 0x2e //  quiet though
// Loopy : 0x20 (marimba 2), note 0x39 // +
// Loopy : 0x53 (elec bass 2), note 0x5D // ++ kind of plucky and short
// Loopy : 0x62 (compu game), note 0x4D/4E    //   ++ short and plinky
// Loopy : 0x0a (Piano2), note 0x3B // +++ warm and bleepy more of an instrument collection in various bits
// Loopy : 0x0a (Piano2), note 0x60 // +++ nice little cursor tick (wood block?) <-- maybe rotate too? tiny bit piercing
// Loopy : 0x07 (synthbass1), note 0x37/8/9 // quiet though                 <-- Lower notes may be good for music bass lone                      
// Loopy : 0x20 (marimba 2), note 0x25/6/7 //
// Loopy : 0x27 (percussion), note 0x60    // +
// Loopy : 0x27 (percussion), note 0x26/5  // ++ (bass drum)
// Loopy : 0x50 (wood bass 1), note 0x2F   // +
// Loopy : 0x58 (bass vib), note 0x24      // + a little echoey
// Loopy : 0x1E (marimba1), note 0x4d // 
// Loopy : 0x53 (elec bass 2), note 0x5D // ++ kind of plucky and short
// Loopy : 0x2A (mute guitar), note 0x58 // - (high plink, but kind of grating)
// Loopy : 0x27 (percussion), note 2b // +++ (no idea what, but it sounds great, kind of SHREDDY!)
// Loopy : 0x2A (mute guitar), note 0x29/B // ++ (low crushy sound)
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
