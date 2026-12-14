
// Copyright 2026 (c) bbbbbr
//
// This software is licensed under:
//
// For the purposes of this project "Share Alike" shall also include
// distribution of the source code and any changes to it.
//
// CC-BY-NC-SA: Attribution Non-Commercial Share Alike Creative Commons
// Attribution-NonCommercial-ShareAlike 4.0 International License
// See: http://creativecommons.org/licenses/by-nc-sa/4.0/

// options_screen.c

#include <gbdk/platform.h>
#include <gbdk/metasprites.h>

#include <stdint.h>
#include <stdbool.h>

#include "gfx.h"
#include "gfx_print.h"
#include "input.h"

#include "sfx_editor.h"

#include "sound.h"

#include "common.h"
#include "fade.h"

#include "game_piece_data.h"


#include "intro_screen_out.h"  // For determining where to start loading font tiles
#include "pet_and_special_tiles_out.h"


#define TILE_LOAD_OFFSET_FONT_VRAM_ABS          (intro_screen_out_TILE_COUNT + SHARED_4BPP_TRANSP_TILE_COUNT)
#define TILE_LOAD_OFFSET_CURSOR_SPRITE (OBJ_TILEGROUP_BASE_512)

#define PET_DOG_HEAD       ((GP_PET_DOG << GP_PET_UPSHIFT) | (GP_SEG_HEAD << GP_SEG_UPSHIFT))
#define SPR_TILE_CURSOR    (PET_DOG_HEAD)  // Tile ID is offset from the Base automatically in hardware

#define SPR_OPTIONS_CURSOR 0 // Cursor is sprite "0"

#define OPTION_MENU_Y_START 0u
#define OPTION_MENU_X_START ((DEVICE_SCREEN_WIDTH - 26u) / 2)     // 16 is about max width of option name + text
#define OPTION_CURSOR_X     ((OPTION_MENU_X_START * 8u) - 16u)    // x8 for Tile width, -16 for space between start of text and cursor sprite
#define OPTION_CURSOR_X_ITEM_INDENT (OPTION_CURSOR_X + (8u * 3u))  // Inset cursor further for Start menu entry since it's inset

#define CURSOR_UPDATE_MASK 0x03 // Only update cursor once every 8 frames
#define CURSOR_BITSHIFT    3
#define CURSOR_LUT_MASK    0x07 << CURSOR_BITSHIFT // 8 offset entries in the LUT

#define PRINT_PAL_VALUE      (PRINT_PAL_TILE_YELLOW)
#define PRINT_PAL_HIGHLIGHT  (PRINT_PAL_TILE_PINK)

#define C_YELLOW (PRINT_PAL_TILE_YELLOW)
#define C_GREY   (PRINT_PAL_TILE_GREY)

static const uint8_t spr_cursor_offset[] = {0,1,2,3,3,2,1,0};


// TODO: fold this into the options menu array?
enum option_menu_entries {
    OPTION_MENU_MIN = 0,

    OPTION_MENU_CH1_INSTRUMENT = 0,
    OPTION_MENU_CH1_NOTE,
    OPTION_MENU_CH1_PITCHBEND,
    // OPTION_MENU_CH1_VELOCITY,

    OPTION_MENU_CH2_INSTRUMENT,
    OPTION_MENU_CH2_NOTE,
    OPTION_MENU_CH2_PITCHBEND,
    // OPTION_MENU_CH2_VELOCITY,

    OPTION_MENU_CH3_INSTRUMENT,
    OPTION_MENU_CH3_NOTE,
    OPTION_MENU_CH3_PITCHBEND,
    // OPTION_MENU_CH3_VELOCITY,

    OPTION_MENU_CH4_INSTRUMENT,
    OPTION_MENU_CH4_NOTE,
    OPTION_MENU_CH4_PITCHBEND,
    // OPTION_MENU_CH4_VELOCITY,

    OPTION_MENU_RESET,

    OPTION_MENU_MAX = OPTION_MENU_RESET,
    OPTION_MENU_DEFAULT = OPTION_MENU_CH1_INSTRUMENT
};


#define INST_COUNT (110)
#define INST_OFF (INST_COUNT)
#define PITCHBEND_OFF (PITCHBEND_MIN)

int n[5] = {[4]=5,[0]=1,2,3,4}; // holds 1,2,3,4,5

const char * ch_instrument_names[INST_COUNT + 1u] = {
    [0x00] = "PIANO 1      ", [0x01] = "HARPSICHORD 1", [0x02] = "VIBRAPHONE 1 ", [0x03] = "DIST GUITAR 1",
    [0x04] = "SAXOPHONE    ", [0x05] = "SYNTH REED 1 ", [0x06] = "JAZZ ORGAN 1 ", [0x07] = "SYNTH BASS 1 ",
    [0x08] = "CATHEDRAL    ", [0x09] = "STRINGS 1    ", [0x0A] = "PIANO 2      ", [0x0B] = "PIANO 3      ",
    [0x0C] = "E.PIANO 1    ", [0x0D] = "E.PIANO 2    ", [0x0E] = "E.PIANO 3    ", [0x0F] = "E.PIANO 4    ",
    [0x10] = "E.PIANO 5    ", [0x11] = "STR PIANO    ", [0x12] = "FLUTE EP     ", [0x13] = "BASS EP      ",
    [0x14] = "HARPSICHORD 2", [0x15] = "HARPSICHORD 3", [0x16] = "HARPSICHORD 4", [0x17] = "FUNKY CLAVI  ",
    [0x18] = "SYNTH CLAVI 1", [0x19] = "SYNTH CLAVI 2", [0x1A] = "HARPSI CLAVI ", [0x1B] = "HARPSI GUITAR",
    [0x1C] = "CHOIR HPSCD  ", [0x1D] = "STRING HPSCD ", [0x1E] = "MARIMBA 1    ", [0x1F] = "STEEL DRUM   ",
    [0x20] = "MARIMBA 2    ", [0x21] = "VIBRAPHONE 2 ", [0x22] = "MUSIC BOX    ", [0x23] = "XYLOPHONE    ",
    [0x24] = "BELLS 1      ", [0x25] = "TREE CHIME   ", [0x26] = "BELLS 2      ", [0x27] = "PERCUSSION   ",
    [0x28] = "ACOUS GUITAR ", [0x29] = "JAZZ GUITAR  ", [0x2A] = "MUTE GUITAR  ", [0x2B] = "12DTR GUITAR ",
    [0x2C] = "HARP         ", [0x2D] = "FEEDBACK     ", [0x2E] = "KOTO         ", [0x2F] = "BANJO        ",
    [0x30] = "STRING GUITAR", [0x31] = "DIST GUITAR 2", [0x32] = "CLARINET     ", [0x33] = "OBOE         ",
    [0x34] = "TRUMPET      ", [0x35] = "VIOLIN       ", [0x36] = "CELLO        ", [0x37] = "CLARI LEAD   ",
    [0x38] = "HARMONICA    ", [0x39] = "TROMBONE     ", [0x3A] = "BAGPIPE      ", [0x3B] = "CORNET       ",
    [0x3C] = "SYNTH REED 2 ", [0x3D] = "POP LEAD     ", [0x3E] = "SYNTH LEAD 1 ", [0x3F] = "SYNTH LEAD 2 ",
    [0x40] = "POWER LEAD   ", [0x41] = "FLUTE        ", [0x42] = "WHISTLE      ", [0x43] = "RECORDER     ",
    [0x44] = "OCARINA      ", [0x45] = "ACCORDION    ", [0x46] = "JAZZ ORGAN 2 ", [0x47] = "JAZZ ORGAN 3 ",
    [0x48] = "ELEC ORGAN   ", [0x49] = "REED ORGAN   ", [0x4A] = "JUNK ORGAN   ", [0x4B] = "STREET ORGAN ",
    [0x4C] = "PIPE ORGAN 1 ", [0x4D] = "PIPE ORGAN 2 ", [0x4E] = "PIPE ORGAN 3 ", [0x4F] = "ROCK ORGAN   ",
    [0x50] = "WOOD BASS 1  ", [0x51] = "ELEC BASS    ", [0x52] = "SYNTH BASS 2 ", [0x53] = "ELEC BASS 2  ",
    [0x54] = "ELEC BASS 3  ", [0x55] = "BASS/PIANO   ", [0x56] = "BASS/ORGAN   ", [0x57] = "BASS/BRASS   ",
    [0x58] = "BASS/VIB     ", [0x59] = "BASS/GUITAR  ", [0x5A] = "FANTASY 1    ", [0x5B] = "FANTASY 2    ",
    [0x5C] = "SYNTH SOUND  ", [0x5D] = "SYNTH ENS 1  ", [0x5E] = "SYNTH ENS 2  ", [0x5F] = "ALARM        ",
    [0x60] = "TWINKLE ECHO ", [0x61] = "INSECT       ", [0x62] = "COMPUTER GAME", [0x63] = "SPACE        ",
    [0x64] = "STRINGS 2    ", [0x65] = "STRINGS 3    ", [0x66] = "CHOIR        ", [0x67] = "BRASS 1      ",
    [0x68] = "BRASS 2      ", [0x69] = "ENSEMBLE 1   ", [0x6A] = "ENSEMBLE 2   ", [0x6B] = "ENSEMBLE 3   ",
    [0x6C] = "ENSEMBLE 4   ", [0x6D] = "ENSEMBLE 5   ", [INST_OFF] = "  --OFF--    "
    };


#define OPT_NO_SETTINGS (0)

#define IS_NUMERIC_VAL  (NULL)

#define ARRAY_MIN()       (0)
#define ARRAY_MAX(array)  (ARRAY_LEN(array) - 1)

#define OPTION_NUM_NONE (0)


static sfx_channel_settings_t sfx[SFX_CHANNEL_COUNT];
static sfx_midi_t sfx_midi;

static const char *const sfxTrackList[] = {
    (const char * const)&sfx_midi
};



typedef struct opt_item {

    uint16_t       menu_y;      // Y position of option menu entry
    int            color;       // Color used for label
    const char *   label;       // Option name

    uint8_t         opt_min; // Size of option values array
    uint8_t         opt_max; // Size of option values array
    const char * * p_text_arr;  // Array of option text strings / values
    uint8_t *       p_curval;    // Pointer to (extern) option variable

} option_item;

#define MENU_Y(n) (OPTION_MENU_Y_START + n)


// See above for meaning of each element
static const option_item options[] = {
        { MENU_Y( 0), C_GREY, "* CH1 INST: ", ARRAY_MIN(),   ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH1].instrument},
        { MENU_Y( 2), C_GREY, "      NOTE: ", NOTE_MIN,      NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH1].note},
        { MENU_Y( 4), C_GREY, " PITCHBEND: ", PITCHBEND_MIN, PITCHBEND_MAX,                  IS_NUMERIC_VAL,      &sfx[SFX_CH1].pitchbend},

        { MENU_Y( 6), C_GREY, "* CH2 INST: ", ARRAY_MIN(),   ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH2].instrument},
        { MENU_Y( 8), C_GREY, "      NOTE: ", NOTE_MIN,      NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH2].note},
        { MENU_Y(10), C_GREY, " PITCHBEND: ", PITCHBEND_MIN, PITCHBEND_MAX,                  IS_NUMERIC_VAL,      &sfx[SFX_CH2].pitchbend},

        { MENU_Y(12), C_GREY, "* CH3 INST: ", ARRAY_MIN(),   ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH3].instrument},
        { MENU_Y(14), C_GREY, "      NOTE: ", NOTE_MIN,      NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH3].note},
        { MENU_Y(16), C_GREY, " PITCHBEND: ", PITCHBEND_MIN, PITCHBEND_MAX,                  IS_NUMERIC_VAL,      &sfx[SFX_CH3].pitchbend},

        { MENU_Y(18), C_GREY, "* CH4 INST: ", ARRAY_MIN(),   ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH4].instrument},
        { MENU_Y(20), C_GREY, "      NOTE: ", NOTE_MIN,      NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH4].note},
        { MENU_Y(22), C_GREY, " PITCHBEND: ", PITCHBEND_MIN, PITCHBEND_MAX,                  IS_NUMERIC_VAL,      &sfx[SFX_CH4].pitchbend},

    
        { MENU_Y(24), C_GREY, "    (RESET) ", OPT_NO_SETTINGS, OPT_NO_SETTINGS,             NULL,                &sfx[SFX_CH4].velocity},

        // { MENU_Y( 0), C_GREY, "CH1 INST: ", ARRAY_MIN(),  ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH1].instrument},
        // { MENU_Y( 2), C_GREY, "    NOTE: ", NOTE_MIN,     NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH1].note},
        // { MENU_Y( 4), C_GREY, "   VELOC: ", VELOCITY_MIN, VELOCITY_MAX,                   IS_NUMERIC_VAL,      &sfx[SFX_CH1].velocity},

        // { MENU_Y( 6), C_GREY, "CH2 INST: ", ARRAY_MIN(),  ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH2].instrument},
        // { MENU_Y( 8), C_GREY, "    NOTE: ", NOTE_MIN,     NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH2].note},
        // { MENU_Y(10), C_GREY, "   VELOC: ", VELOCITY_MIN, VELOCITY_MAX,                   IS_NUMERIC_VAL,      &sfx[SFX_CH2].velocity},

        // { MENU_Y(12), C_GREY, "CH3 INST: ", ARRAY_MIN(),  ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH3].instrument},
        // { MENU_Y(14), C_GREY, "    NOTE: ", NOTE_MIN,     NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH3].note},
        // { MENU_Y(16), C_GREY, "   VELOC: ", VELOCITY_MIN, VELOCITY_MAX,                   IS_NUMERIC_VAL,      &sfx[SFX_CH3].velocity},

        // { MENU_Y(18), C_GREY, "CH4 INST: ", ARRAY_MIN(),  ARRAY_MAX(ch_instrument_names), ch_instrument_names, &sfx[SFX_CH4].instrument},
        // { MENU_Y(20), C_GREY, "    NOTE: ", NOTE_MIN,     NOTE_MAX,                       IS_NUMERIC_VAL,      &sfx[SFX_CH4].note},
        // { MENU_Y(22), C_GREY, "   VELOC: ", VELOCITY_MIN, VELOCITY_MAX,                   IS_NUMERIC_VAL,      &sfx[SFX_CH4].velocity},
        
        // { MENU_Y(24), C_GREY, "   RESET: ", OPT_NO_SETTINGS, OPT_NO_SETTINGS,             NULL,                &sfx[SFX_CH4].velocity},
    };



static int8_t options_menu_index = OPTION_MENU_DEFAULT;


static void compile_sfx_to_loopy_midi(void);
static void sfx_editor_init_sfx(void);
static void sfx_editor_draw_all_menu_items(void);
static void sfx_editor_cursor_update(int8_t);
static void sfx_editor_setting_update(int8_t);
static void sfx_editor_setting_draw(int8_t);
static void sfx_editor_draw(void);
static void sfx_editor_exit_cleanup(void);
static void sfx_editor_cursor_animate(void);


static void compile_sfx_to_loopy_midi(void) {


    sfx_midi.delay         = 0u;
    sfx_midi.midi_data_len = 0u;

    uint8_t pack_idx = 0u;  // Separate from ch to pack over unused channels
    for (uint8_t ch = SFX_CH1; ch <= SFX_CH4; ch++) {

        if (sfx[ch].instrument != INST_OFF) {
            sfx_midi.data[pack_idx++] = LOOPY_MIDI_CMD_PROG_CHANGE | ch; // = CMD | Channel
            sfx_midi.data[pack_idx++] = sfx[ch].instrument;

            sfx_midi.data[pack_idx++] = LOOPY_MIDI_CMD_NOTE_ON | ch; // = CMD | Channel
            sfx_midi.data[pack_idx++] = sfx[ch].note;
            sfx_midi.data[pack_idx++] = sfx[ch].velocity;

            sfx_midi.midi_data_len += SFX_BYTES_PER_CHAN;

            if (sfx[ch].pitchbend != PITCHBEND_OFF) {
                sfx_midi.data[pack_idx++] = LOOPY_MIDI_CMD_PITCHBEND | ch; // = CMD | Channel
                sfx_midi.data[pack_idx++] = PITCHBEND_LSB_UNUSED;
                sfx_midi.data[pack_idx++] = sfx[ch].pitchbend;

                sfx_midi.midi_data_len += SFX_BYTES_PER_PITCHBEND;
                pack_idx++;
            }
        }
        // TODO: May need/want to populate unused channels with a stop? Or not?
    }

    // Pad rest of array with 0 - not needed but helpful for review
    while (pack_idx < SFX_MIDI_SEGMENT_DATA_SZ) {
        sfx_midi.data[pack_idx++] = 0x00u;
    }
}


static void sfx_editor_init_sfx(void) {
    for (uint8_t c = SFX_CH1; c <= SFX_CH4; c++) {
        sfx[c].instrument = INST_OFF;
        sfx[c].note       = NOTE_DEFAULT;
        sfx[c].velocity   = VELOCITY_DEFAULT;
        sfx[c].pitchbend  = PITCHBEND_OFF;
    }
}


// Redraw all menu entries
static void sfx_editor_draw_all_menu_items(void) {
    for (int c = OPTION_MENU_MIN; c <= OPTION_MENU_MAX; c++) {  // TODO
        sfx_editor_setting_draw(c);
    }
}


// Update which option is currenrlt selected
static void sfx_editor_cursor_update(int8_t dir) {

/*
    // Play a sound when moving the cursor
    if (dir != 0)
        PLAY_SOUND_OPTION_CURSOR_MOVE;  // TODO
*/
    // Update menu selection
    options_menu_index += dir;

    // Handle wraparound
    if (options_menu_index < OPTION_MENU_MIN) {
        options_menu_index = OPTION_MENU_MAX;
    }
    else if (options_menu_index > OPTION_MENU_MAX) {
        options_menu_index = OPTION_MENU_MIN;
    }

    // Note: Moving the menu cursor sprite is turned off here.
    //       Instead it gets updated in the main options screen handler
}



// Update the currently selected option's value
static void sfx_editor_setting_update(int8_t dir) {

    const option_item * p_opt = &options[options_menu_index];

    int16_t cur_value = *p_opt->p_curval;

    // Only update entries that have settings
    if (p_opt->opt_max > OPT_NO_SETTINGS) {

        // Update setting
        cur_value += dir;

        // Handle Min/Max
        if      (cur_value < p_opt->opt_min) { cur_value = p_opt->opt_min; }
        else if (cur_value > p_opt->opt_max) { cur_value = p_opt->opt_max; }

        *p_opt->p_curval = (uint8_t)cur_value;

        sfx_editor_setting_draw(options_menu_index);
    }
}


// Print an option's name and current value
static void sfx_editor_setting_draw(int8_t option_id) {

    const option_item * p_opt = &options[option_id];

    // Display option Titles using a different color (except Start)
    PRINT_PAL(p_opt->color);

    // Print option Title
    // (they have trailing spaces)
    PRINTXY(OPTION_MENU_X_START,
            p_opt->menu_y,
            p_opt->label, 0);

    // Restore default palette
    PRINT_PAL(PRINT_PAL_VALUE);

    // Next print the current setting value, using the
    // print cursor at the end of the previous print
    //
    // Don't print current settings for "Start Game" menu entry
    if (p_opt->opt_max > OPT_NO_SETTINGS) {

        switch (option_id) {
            // This should probs be a function pointer to a optional custom output formatter per menu entry
            case OPTION_MENU_CH1_PITCHBEND:
            case OPTION_MENU_CH2_PITCHBEND:
            case OPTION_MENU_CH3_PITCHBEND:
            case OPTION_MENU_CH4_PITCHBEND:
                if (*(p_opt->p_curval) == PITCHBEND_OFF) PRINT("OFF", 0);                    
                else                                     PRINT_HEX_U8( *(p_opt->p_curval) ); PRINT(" ", 0);
                break;
            default: 
                // Always print hex value
                PRINT_HEX_U8( *(p_opt->p_curval) );
                break;
        }

        // Then string if present
        if (p_opt->p_text_arr != IS_NUMERIC_VAL) {
            PRINT(" ", 0);
            PRINT(p_opt->p_text_arr[ *(p_opt->p_curval) ], 0);
        }
    }
}


static void sfx_editor_sprites_init(void) {

    // Use a pet tile as a cursor, so load the pet tiles into the chosen tile obj area
    set_bkg_tiles_target_screen_a_or_b(LAYER_SCREEN_A);
    set_bkg_4bpp_data(TILE_LOAD_OFFSET_CURSOR_SPRITE, pet_and_special_tiles_out_TILE_COUNT, pet_and_special_tiles_out_tiles);
    set_fade_target_4bpp_palette(PAL_ASSIGN_OBJ_0, pet_and_special_tiles_out_PALETTE_COUNT, pet_and_special_tiles_out_palettes);

    set_sprite_tile(SPR_OPTIONS_CURSOR, SPR_TILE_CURSOR);
    set_sprite_prop(SPR_OPTIONS_CURSOR, S_8x8 | S_FLIPX | S_PAL0);

    SHOW_SPRITES;
}


static void sfx_editor_exit_cleanup(void) {

    palette_fade_start(FADE_TO_BLACK);
    palette_fade_wait_completed();

    HIDE_SPRITES;  // TODO

    // TODO: Fill BG0 tilemap with empty tiles
    hide_sprites_range(0, MAX_HARDWARE_SPRITES);

    // Clear BG0 (where the text is printed)
    fill_bkg_rect(0, 0, DEVICE_SCREEN_BUFFER_WIDTH, DEVICE_SCREEN_BUFFER_HEIGHT, SHARED_4BPP_TRANSP_TILE_ID_START);
    VDP.BG_SCROLL[BG0_SCROLL_Y] = 0;
}


// Assumes and relies on "intro_screen" (title) having run and initialized
void sfx_editor_init(void) {  // TODO

    // Rely on Title screen graphics loading for Background image and Font tiles / drawing setup
    load_8x16_font_tiles(TILE_LOAD_OFFSET_FONT_VRAM_ABS, 0u);  // No use of sprite printing, OAM tile load start is a shim

    // SHOW_BKG;

    sfx_editor_init_sfx();

    options_menu_index = OPTION_MENU_DEFAULT;

    load_8x16_font_tilemap_palettes();

    // sfx_editor_title_draw();  // obsolete
    sfx_editor_draw_all_menu_items();

    // // Reveal sprite last since other screen setup/drawing is slow
    sfx_editor_sprites_init();
    sfx_editor_cursor_update(0);
    palette_fade_start(FADE_TO_TARGET);

    // // Update music status to match option menu setting
    // MusicUpdateStatus();

}


static void sfx_editor_cursor_animate(void) {
    // Update cursor every N frames
    if ((sys_time & CURSOR_UPDATE_MASK) == CURSOR_UPDATE_MASK) {
        // Animate the cursor with a mild bounce
        // Indent if it's one of the fixed/control menu items
        uint8_t cursor_x = OPTION_CURSOR_X;
        move_sprite(SPR_OPTIONS_CURSOR,
                    cursor_x,
                    (((options[options_menu_index].menu_y) * 8) + 4)  // + 2 is sprite vs bg offset
                    + spr_cursor_offset[(sys_time & CURSOR_LUT_MASK) >> CURSOR_BITSHIFT] - 2);
    }
}


void sfx_editor_handle(void) {

    // Cursor Updates
    if (KEY_TICKED(J_UP)) {

        sfx_editor_cursor_update(-1);
    }
    else if (KEY_TICKED(J_DOWN)) {

        sfx_editor_cursor_update(1);
    }

    // Change value of current option
    else if (KEY_TICKED(J_LEFT)) {

        sfx_editor_setting_update(-1);
    }
    else if (KEY_TICKED(J_RIGHT)) {

        sfx_editor_setting_update(1);
    }

    else if (KEY_TICKED(J_A)) {
        if (options_menu_index == OPTION_MENU_RESET) {
            sfx_editor_init_sfx();
            sfx_editor_draw_all_menu_items();
        }
        else sfx_editor_setting_update(10);
    }
    else if (KEY_TICKED(J_B)) {
        sfx_editor_setting_update(-10);
    }

    else if (KEY_TICKED(J_RTRIG)) {
        sfx_editor_setting_update(100);
    }
    else if (KEY_TICKED(J_LTRIG)) {
        sfx_editor_setting_update(-100);
    }

    // Compile and play sfx
    else if (KEY_TICKED(J_START)) {

        compile_sfx_to_loopy_midi();

        // DEBUG OUTPUT
            PRINT_POS(0,26);
            PRINT_HEX_U8(sfx_midi.delay);
            PRINT(" ",0);
            PRINT_HEX_U8(sfx_midi.midi_data_len);
            PRINT(" ",0);
            
            for (uint8_t c = 0; c < 13; c++) {
                // PRINT(" ",0);
                PRINT_HEX_U8(sfx_midi.data[c]);
            }
        // END DEBUG OUTPUT

        // Don't play if no instruments were selected
        if (sfx_midi.midi_data_len != 0u) {
            bios_playSfx(&soundState, 0x80, 0, &sfxTrackList);
        }
    }

    // Go back to Intro Screen
    else if (KEY_TICKED(J_X)) {

        sfx_editor_exit_cleanup();
        game_state = GAME_INTRO_INIT;
    }

    sfx_editor_cursor_animate();
}
