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

// == START LOOPY AUDIO ==


#define LOOPY_JAZZ_ORG_1      0X06
#define LOOPY_SYNTHBASS_1     0X07
#define LOOPY_PIANO_2         0X0A
#define LOOPY_HARPS_4         0X16
#define LOOPY_CLAVI_1         0X18
#define LOOPY_MARIMBA1        0X1E
#define LOOPY_MARIMBA_2       0X20
#define LOOPY_MUSIC_BOX       0X22
#define LOOPY_XYLOPHONE       0X23
#define LOOPY_PERCUSSION      0X27
#define LOOPY_MUTE_GUITAR     0X2A
#define LOOPY_HARP            0X2C
#define LOOPY_KOTO            0X2E
#define LOOPY_BANJO           0X2F
#define LOOPY_WOOD_BASS_1     0X50
#define LOOPY_ELEC_BASS_2     0X53
#define LOOPY_ELEC_BASS_3     0X54
#define LOOPY_BASS_VIB        0X58
#define LOOPY_SYNTHSOUND      0X5C
#define LOOPY_COMPUTER_GAME   0X62


#define MIDRANGE(min, max) (((max - min) / 2) + min)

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

#define LOOPY_MIDI_DELAY_NONE         0u

#define SFX_CHANNEL_COUNT 4u
#define MIDI_CH1 0u
#define MIDI_CH2 1u
#define MIDI_CH3 2u
#define MIDI_CH4 3u


#define MIDI_SEG_HEADER(len)                           (LOOPY_MIDI_DELAY_NONE), (len)
#define MIDI_SEG_HEADER_DELAY(delay, len)              (delay), (len)
#define MIDI_NOTE_ON(channel, note)                    (LOOPY_MIDI_CMD_NOTE_ON    | channel), (note), (VELOCITY_DEFAULT)
#define MIDI_NOTE_ON_VELOCITY(channel, note, velocity) (LOOPY_MIDI_CMD_NOTE_ON    | channel), (note), (velocity)
#define MIDI_NOTE_OFF(channel, note)                   (LOOPY_MIDI_CMD_NOTE_OFF   | channel), (note), (VELOCITY_OFF)
#define MIDI_INSTRUMENT(channel, instrument)           (LOOPY_MIDI_CMD_INSTRUMENT | channel), (instrument)
#define MIDI_PITCHBEND(channel, bend_msb)              (LOOPY_MIDI_CMD_PITCHBEND  | channel), (PITCHBEND_LSB_UNUSED), (bend_msb)
#define MIDI_CONTROLLER_CHANGE(channel, ctrl, data)    (LOOPY_MIDI_CMD_CONTROLLER | channel), (ctrl), (data)

#define MIDI_INST_AND_NOTE_ON(channel, instrument, note)  MIDI_INSTRUMENT((channel), (instrument)), MIDI_NOTE_ON((channel), (note))
//
// Instrument: 
// Per-Channel
// [Enabled]
// [Instrument: 0x0 - 0x6D,  program change] 
// [Note:       0x24 - 0x60, note on]
// [Velocity:   > 0,         note on]
//
// NoteOn: 0x90+ch, note, velocity
// ProgramChange: 0xC0+ch, instrument


// 0x00, // Delay 0
// 0x0F, // MidiData 15 bytes
// 0xC0, 0x60,       // ProgramChange Channel=1 Instrument=60h
// 0x90, 0x38, 0x40, // NoteOn Channel=1 Note=38h Velocity=40h
// 0xC1, 0x5C,       // ProgramChange Channel=2 Instrument=5Ch
// 0x91, 0x38, 0x40, // NoteOn Channel=2 Note=38h Velocity=40h
// 0xC3, 0x50,       // ProgramChange Channel=4 Instrument=50h
// 0x93, 0x38, 0x40, // NoteOn Channel=4 Note=38h Velocity=40h

typedef struct sfx_channel_midi_t {
    // Program Change command
    uint8_t program_change_cmd;
    uint8_t instrument;

    // Note-On command
    uint8_t note_on_cmd;
    uint8_t note;
    uint8_t velocity;
} sfx_channel_midi_t;


typedef struct sfx_channel_pitchblend_midi_t {
    // Program Change command
    uint8_t pitchbend_cmd;
    uint8_t bend_byte_low_unused;
    uint8_t bend_byte_high;
} sfx_channel_pitchblend_midi_t;


#define SFX_BYTES_PROG_CHANGE 2u
#define SFX_BYTES_NOTE_ON     3u
#define SFX_BYTES_PER_CHAN      (sizeof(sfx_channel_midi_t))
#define SFX_BYTES_PER_PITCHBEND (sizeof(sfx_channel_pitchblend_midi_t))

// Size array to max amount (all channels with instruments, note-on and pitchblend)
#define SFX_MIDI_SEGMENT_DATA_SZ   (SFX_CHANNEL_COUNT * (SFX_BYTES_PER_CHAN + SFX_BYTES_PER_PITCHBEND))


typedef struct sfx_midi_t {
    uint8_t delay;
    uint8_t midi_data_len;

    uint8_t data[SFX_MIDI_SEGMENT_DATA_SZ];
} sfx_midi_t;



typedef struct sfx_channel_settings_t {
    uint8_t instrument;
    uint8_t note;
    uint8_t velocity;
    uint8_t pitchbend;
} sfx_channel_settings_t;

// == END LOOPY AUDIO ==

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

void loopy_play_sfx(uint8_t sfx_track);

void PlayFx(SOUND_CHANNEL channel, uint8_t mute_frames, ...);
// void MusicPlay(const unsigned char * music[], unsigned char loop);
void MusicPlay(const unsigned char music[], const unsigned int music_seq_offset[], unsigned char loop);
void MusicUpdateStatus(void);
void MusicStop(void);
void update_gbt_music(void);

#endif