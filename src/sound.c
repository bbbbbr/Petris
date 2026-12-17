#include <stdarg.h>

#include "sound.h"
#include "audio_common.h"

// #include "gbt_player.h"
// #include "options.h"

#define MUSIC_NONE 0
uint8_t music_mute_frames = 0;
void * last_music = MUSIC_NONE;

const uint8_t FX_REG_SIZES[] = {5, 4, 5, 4, 3};
const uint16_t FX_ADDRESS[] = {0xFF10, 0xFF16, 0xFF1A, 0xFF20, 0xFF24};

// uncompressed sizes of audio tracks
//
// villainsofhiphop.b0.mod,CODE,3045,
// boss_fight.b0.mod,CODE,1217,
// freeost_charselect.b0.mod,CODE,2411,
// twilight_drive.b0.mod,CODE,2998,
//
// Arrays for storing the decompressed audio output in non-banked RAM
#define MUSIC_LEN_BYTES_MAX      3100 // WARNING: MUST UPDATE if uncompressed audio size increases
#define MUSIC_SEQ_ADDR_COUNT_MAX 20
uint8_t music_decompressed[MUSIC_LEN_BYTES_MAX];
unsigned char * music_seq_addrs[MUSIC_SEQ_ADDR_COUNT_MAX];



struct soundstate_t soundState;

const char loopy_test_sfx[] = {
/*    // Single MidiData segment    
    0x00, // Delay 0
    0x0F, // MidiData 15 bytes
    0xC0, 0x60,       // ProgramChange Channel=1 Instrument=60h
    0x90, 0x38, 0x40, // NoteOn Channel=1 Note=38h Velocity=40h
    0xC1, 0x5C,       // ProgramChange Channel=2 Instrument=5Ch
    0x91, 0x38, 0x40, // NoteOn Channel=2 Note=38h Velocity=40h
    0xC3, 0x50,       // ProgramChange Channel=4 Instrument=50h
    0x93, 0x38, 0x40, // NoteOn Channel=4 Note=38h Velocity=40h
*/

0x01, // Delay 1
0x05, // MidiData 6 bytes
0xC1, 0x5C,       // ProgramChange Channel=2 Instrument=5Ch
0x91, 0x3C, 0x60, // NoteOn Channel=2 Note=3Ch Velocity=40h    
/*
    // Single MidiData segment    
    0x00, // Delay 0
    0x0F, // MidiData 15 bytes
    0xC0, 0x60,       // ProgramChange Channel=1 Instrument=60h
    0x90, 0x38, 0x40, // NoteOn Channel=1 Note=38h Velocity=40h
    0xC1, 0x5C,       // ProgramChange Channel=2 Instrument=5Ch
    0x91, 0x38, 0x40, // NoteOn Channel=2 Note=38h Velocity=40h
    0xC3, 0x50,       // ProgramChange Channel=4 Instrument=50h
    0x93, 0x38, 0x40, // NoteOn Channel=4 Note=38h Velocity=40h
*/
};


const char loopy_test_track[] = {
// Track header:
// - Timer rate (u16); 2,000,000 / timer rate = ticks per second.
// - Control value (u16); Primarily sets channel volume.
//
// All delays are in timer ticks. 24 ticks per quarter note.
// BPM = 60 * (ticks per second / 24).
// Therefore timer rate = 5,000,000 / BPM    
//
// Header
// TIMER RATE, 
    0x87, 0xA2, // Timer rate = 2000000 / 0x8742 = 57.6
                // BPM = 60 * (ticks per second / 24), so: (57.6/ 24) * 60 = 144 BPM
                // All delays are in timer ticks. 24 ticks per quarter note.
//  CONTROL    
    0x08, 0xA0, // Channel 2/3 high volume, Channel 4 mid volume

// MidiData segment
    // DELAY
        0x00,
    // LEN
        0x0F,
    // MIDI DATA
        0xC0, 0x60, 0x90, 0x38, 0x40, 0xC1, 0x5C, 0x91, 0x38, 0x40, 0xC3, 0x50, 0x93, 0x38, 0x40,
// DELAY, LEN,  MIDI DATA
    0x04, 0x03, 0x90, 0x38, 0x00,
    0x07, 0x03, 0x91, 0x38, 0x00,
    0x01, 0x06, 0x90, 0x3C, 0x40, 0x91, 0x3C, 0x40,
    0x04, 0x03, 0x90, 0x3C, 0x00,
    0x05, 0x03, 0x91, 0x3C, 0x00,
    0x03, 0x06, 0x90, 0x3F, 0x40, 0x91, 0x3F, 0x40,
    0x04, 0x03, 0x90, 0x3F, 0x00,
    0x02, 0x03, 0x91, 0x3F, 0x00,
    0x06, 0x06, 0x90, 0x46, 0x40, 0x91, 0x46, 0x40,
    0x04, 0x03, 0x90, 0x46, 0x00,
    0x04, 0x03, 0x91, 0x46, 0x00,
    0x04, 0x0C, 0x90, 0x4B, 0x40, 0x91, 0x4B, 0x40, 0x93, 0x38, 0x00, 0x93, 0x3A, 0x40,
    0x04, 0x03, 0x90, 0x4B, 0x00,
    0x03, 0x03, 0x91, 0x4B, 0x00,
    0x05, 0x06, 0x90, 0x4F, 0x40, 0x91, 0x4F, 0x40,
    0x04, 0x03, 0x90, 0x4F, 0x00,
    0x04, 0x03, 0x91, 0x4F, 0x00,
    0x8D, 0x03, 0x93, 0x3A, 0x00,

// TrackChange segment:
// - Delay (u8)
// - 0xFE
// - Next index (u16); index in current trackList, or 0xFFFF=STOP


// TrackLoop segment:
// - Delay (u8)
// - 0xFF

// TrackChange or TrackLoop segment    
    0x00,       // Delay 0
    0xFE,       // Track Change
    0xFF, 0xFF  // Index of next track = 0xFFFF = STOP
};

const char *const musicTrackList[] = {
    loopy_test_track
};

const char *const sfxTrackList[] = {
    loopy_test_sfx
};


// https://github.com/kasamikona/Loopy-Tools/blob/master/Documentation/Music%20track%20format.txt
//
// "To stop music, play a track that changes instrument on all channels and then stops.
//  The BIOS contains a track list at 0x7F88 with a suitable track for this at index 0."


// Seems to be running ok alongside gameplay/etc - should probably pause for printing?
// Plays but if started too soon at startup has some skips and hiccups, maybe some skipped notes but might be ok after that?
void music_bios_driver_init(void) {
    biosvar_autoSoundState = &soundState;
}

void loopy_music_test_play(void) {
    bios_playBgm(&soundState, 0x80, 0, &musicTrackList);
}

void loopy_sfx_test_play(void) {
    bios_playSfx(&soundState, 0x80, 0, &sfxTrackList);
}

void loopy_play_sfx(uint8_t sfx_track) {
    // bios call may crash if passed invalid data (midi segment length probably)
    if (sfx_track < loopy_game_sfx_sz) {
        bios_playSfx(&soundState, 0x80, sfx_track, &loopy_game_sfx_tracklist);
    }
}



void PlayFx(SOUND_CHANNEL channel, uint8_t mute_frames, ...) {  // TODO: Loopy SFX    
/*
	uint8_t i;
	uint8_t* reg = (uint8_t*)FX_ADDRESS[channel];
	va_list list;

	va_start(list, mute_frames);
	for(i = 0; i < FX_REG_SIZES[channel]; ++i, ++reg) {
		*reg = va_arg(list, INT16);
	}
	va_end(list);

	if (channel != CHANNEL_5) {
		gbt_enable_channels(~(0xF & (1 << channel)));
	}
*/
	music_mute_frames = mute_frames;
}


void MusicStop(void) {  // TODO
    // gbt_stop();

    // Reset last_music so that music will resume properly.
    last_music = MUSIC_NONE;
}

// Added decompression support
// Requires modified mod2gbt which produces a single large array and list of offsets
void MusicPlay(const unsigned char music_compressed[], const unsigned int music_seq_offset[], unsigned char loop) {  // TODO

/*
    uint8_t c;

    if (music_compressed != last_music) {

        // Pause music before starting decompression so that
        gbt_stop();

        // Decompress music
        UNAPACK(music_compressed, music_decompressed);

        // Rewrite sequence table
        for (c = 0; c < MUSIC_SEQ_ADDR_COUNT_MAX; c++) {

            // If address offset is end-of-sequence indicator
            // rewrite it to 0x0000 that gbt_player expects
            // and break out of the loop
            if (music_seq_offset[c] == 0xFFFF) {
                music_seq_addrs[c] = 0x0000;
                break;
            } else {
                music_seq_addrs[c] = music_decompressed + music_seq_offset[c];
            }
        }

        last_music = (void *) music_compressed;
        gbt_play(music_seq_addrs, 0, 7); // Force bank to 0, no bank
        gbt_loop(loop);
        // REFRESH_BANK; // WARNING: re-enable if using banking with an MBC
    }
    */
}


void MusicUpdateStatus(void) {  // TODO

/*
    if (game_options.music == OPTION_MUSIC_TWILIGHT)
        MusicPlay(twilight_drive_mod, twilight_drive_mod_Data, GBT_LOOP_YES);
    else if (game_options.music == OPTION_MUSIC_UPBEAT)
        MusicPlay(freeost_charselect_mod, freeost_charselect_mod_Data, GBT_LOOP_YES);
   else if (game_options.music == OPTION_MUSIC_CHILL)
       MusicPlay(villainsofhiphop_mod, villainsofhiphop_mod_Data, GBT_LOOP_YES);
    else
        MusicStop();
*/        
}

void update_gbt_music(void) {  // TODO
    // gbt_update();
}
