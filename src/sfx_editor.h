// sfx_editor.h

#ifndef SFX_EDITOR_H
#define SFX_EDITOR_H


#define MIDRANGE(min, max) (((max - min) / 2) + min)

#define LOOPY_MIDI_CMD_PROG_CHANGE 0xC0u
#define LOOPY_MIDI_CMD_NOTE_ON     0x90u
#define LOOPY_MIDI_CMD_PITCHBEND   0xE0u



#define NOTE_MIN          0x24u
#define NOTE_MAX          0x60u
#define NOTE_DEFAULT      (MIDRANGE(NOTE_MIN,NOTE_MAX))
#define VELOCITY_MIN      0x01u     
#define VELOCITY_MAX      0x7Fu
#define VELOCITY_DEFAULT  (MIDRANGE(VELOCITY_MIN,VELOCITY_MAX))
#define PITCHBEND_MIN         0x00u     
#define PITCHBEND_MAX         0x7Fu
#define PITCHBEND_LSB_UNUSED  0x00u
#define PITCHBEND_DEFAULT  (MIDRANGE(PITCHBEND_MIN,PITCHBEND_MAX))

#define SFX_CHANNEL_COUNT 4u
#define SFX_CH1 0u
#define SFX_CH2 1u
#define SFX_CH3 2u
#define SFX_CH4 3u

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


void sfx_editor_init(void);
void sfx_editor_handle(void);

#endif // SFX_EDITOR_H