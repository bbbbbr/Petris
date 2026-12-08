#include <stdarg.h>

#include "sound.h"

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


const char loopy_test_track[] = {
    0x87, 0xA2, 0x08, 0xA0,
    0x00, 0x0F, 0xC0, 0x60, 0x90, 0x38, 0x40, 0xC1, 0x5C, 0x91, 0x38, 0x40, 0xC3, 0x50, 0x93, 0x38, 0x40,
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
    0x00, 0xFE, 0xFF, 0xFF
};

const char *const musicTrackList[] = {
    loopy_test_track
};



// Seems to be running ok alongside gameplay/etc - should probably pause for printing?
// Plays but if started too soon at startup has some skips and hiccups, maybe some skipped notes but might be ok after that?
void loopy_music_test_init(void) {

    // Play some music
    biosvar_autoSoundState = &soundState;
}

void loopy_music_test_play(void) {
    bios_playBgm(&soundState, 0x80, 0, &musicTrackList);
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
