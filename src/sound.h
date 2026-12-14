#ifndef SOUND_H
#define SOUND_H

#include <gbdk/platform.h>


typedef enum {
	CHANNEL_1,
	CHANNEL_2,
	CHANNEL_3,
	CHANNEL_4,
	CHANNEL_5
} SOUND_CHANNEL;

#define GBT_LOOP_NO  0
#define GBT_LOOP_YES 1

#define NOTE_MIN          0x24u
#define NOTE_MAX          0x60u
#define NOTE_DEFAULT      (MIDRANGE(NOTE_MIN,NOTE_MAX))
#define VELOCITY_OFF      0x00u
#define VELOCITY_MIN      0x01u
#define VELOCITY_MAX      0x7Fu
#define VELOCITY_DEFAULT  (MIDRANGE(VELOCITY_MIN,VELOCITY_MAX))
#define PITCHBEND_MIN         0x00u
#define PITCHBEND_MAX         0x7Fu
#define PITCHBEND_LSB_UNUSED  0x00u
#define PITCHBEND_DEFAULT  (MIDRANGE(PITCHBEND_MIN,PITCHBEND_MAX))

#define LOOPY_MIDI_CMD_NOTE_OFF    0x80u
#define LOOPY_MIDI_CMD_NOTE_ON     0x90u
#define LOOPY_MIDI_CMD_CONTROLLER  0xB0u
#define LOOPY_MIDI_CMD_INSTRUMENT  0xC0u
#define LOOPY_MIDI_CMD_PITCHBEND   0xE0u

#define LOOPY_MIDI_CTRL_SUSTAIN_PEDAL 0x40u

#define SFX_CHANNEL_COUNT 4u
#define SFX_CH1 0u
#define SFX_CH2 1u
#define SFX_CH3 2u
#define SFX_CH4 3u

#define MIDI_NOTE_ON(channel, note)                    (LOOPY_MIDI_CMD_NOTE_ON    | channel), (note), (VELOCITY_DEFAULT)
#define MIDI_NOTE_ON_VELOCITY(channel, note, velocity) (LOOPY_MIDI_CMD_NOTE_ON    | channel), (note), (velocity)
#define MIDI_NOTE_OFF(channel, note)                   (LOOPY_MIDI_CMD_NOTE_OFF   | channel), (note), (VELOCITY_OFF)
#define MIDI_INSTRUMENT(channel, instrument)           (LOOPY_MIDI_CMD_INSTRUMENT | channel), (instrument)
#define MIDI_PITCHBEND(channel, bend_msb)              (LOOPY_MIDI_CMD_PITCHBEND  | channel), (PITCHBEND_LSB_UNUSED), (bend_msb)
#define MIDI_CONTROLLER_CHANGE(channel, ctrl, data)    (LOOPY_MIDI_CMD_CONTROLLER | channel), (ctrl), (data)


// External mod music data from gbt_player's mod2gbt
extern const unsigned int boss_fight_mod_Data[];
extern const unsigned int twilight_drive_mod_Data[];
extern const unsigned int freeost_charselect_mod_Data[];
extern const unsigned int villainsofhiphop_mod_Data[];
// extern const unsigned int falling_asleep_mod_Data[];

extern const unsigned char boss_fight_mod[];
extern const unsigned char twilight_drive_mod[];
extern const unsigned char freeost_charselect_mod[];
extern const unsigned char villainsofhiphop_mod[];
// extern const unsigned char falling_asleep_mod[];


extern struct soundstate_t soundState;
extern const char *const musicTrackList[];
extern void music_bios_driver_init(void);
extern void loopy_music_test_play(void);
extern void loopy_sfx_test_play(void);


extern uint8_t music_mute_frames;

void PlayFx(SOUND_CHANNEL channel, uint8_t mute_frames, ...);
// void MusicPlay(const unsigned char * music[], unsigned char loop);
void MusicPlay(const unsigned char music[], const unsigned int music_seq_offset[], unsigned char loop);
void MusicUpdateStatus(void);
void MusicStop(void);
void update_gbt_music(void);

#endif