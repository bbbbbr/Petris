
// options.h

#ifndef OPTIONS_H
#define OPTIONS_H

#define OPTION_SETTING_MIN 0

// Speed breakdown by difficulty level

// FpD:   Frames between Drop
// Inc:   Decrease FpD once every Inc Levels
// Msec:  Msec between Drop
// Diff:  Subjective Difficulty
// % Max: Speed % of max
// EZ:    Easy
// NM:    Normal
// HD:    Hard
// EX:    Expert
// BT:    Beast

// FpD Inc Msec    Diff        % Max   EZ  NM  HD  EX  BT
// 60  1   1000    Slow/Easy   5       1
// 45  1   750     Med Easy    7       10  1
// 30  1   500     Med         10      20  10
// 20  2   333     Med Harder  15      30  20
// 15  2   250     Hard Easy   20      40  30  1
// 10  5   167     Hardish     30          40  10
// 8   0   133     Hard        38              20  1
// 7   0   100     Hard Hard   50              30  10
// 6   0   83      Hard Hard   60              40  20  1
// 5   0   67      V HARD      75                  30  10
// 4   0   67      V HARD      75                  40  20
// 4   0   50      V-V HARD    100                     30
// 3   0   50      V-V HARD    100                     40

// Game Type Level
//
// Note: Make sure all values fit bitwise in LINK_DATA_MASK
enum option_game_type_entries {

    OPTION_GAME_TYPE_MIN,

    OPTION_GAME_TYPE_LONG_PET = OPTION_GAME_TYPE_MIN,
    OPTION_GAME_TYPE_CRUNCH_UP,
    OPTION_GAME_TYPE_PET_CLEANUP,
    OPTION_GAME_TYPE_LEVEL_UP,
    OPTION_GAME_TYPE_MARATHON,

    OPTION_GAME_TYPE_MAX     = OPTION_GAME_TYPE_MARATHON,
    OPTION_GAME_TYPE_COUNT   = OPTION_GAME_TYPE_MAX + 1,
    OPTION_GAME_TYPE_DEFAULT = OPTION_GAME_TYPE_LONG_PET,
    // OPTION_GAME_TYPE_DEFAULT = OPTION_GAME_TYPE_CRUNCH_UP
    // OPTION_GAME_TYPE_DEFAULT = OPTION_GAME_TYPE_PET_CLEANUP

    OPTION_GAME_TYPE_NONE
};


// Game Difficulty Level
enum option_difficulty_entries {
    OPTION_DIFFICULTY_EASY, // = OPTION_DIFFICULTY_MIN,
    OPTION_DIFFICULTY_NORMAL,
    OPTION_DIFFICULTY_HARD,
    OPTION_DIFFICULTY_EXPERT,
    OPTION_DIFFICULTY_BEAST,

    OPTION_DIFFICULTY_MAX     = OPTION_DIFFICULTY_BEAST,
    OPTION_DIFFICULTY_COUNT   = OPTION_DIFFICULTY_MAX + 1,
    OPTION_DIFFICULTY_DEFAULT = OPTION_DIFFICULTY_NORMAL
};


// Visual Hinting
enum option_visual_hints_entries {
    OPTION_VISUAL_HINTS_ON,// = OPTION_VISUAL_HINTS_MIN,
    OPTION_VISUAL_HINTS_OFF,

    OPTION_VISUAL_HINTS_DEFAULT = OPTION_VISUAL_HINTS_ON
};


// High Contrast mode for non-backlit and small sized displays
enum option_high_contrast_entries {
    OPTION_HIGH_CONTRAST_OFF, // = OPTION_HIGH_CONTRAST_MIN,
    OPTION_HIGH_CONTRAST_MED,
    OPTION_HIGH_CONTRAST_HI,
    OPTION_HIGH_CONTRAST_HI_2,
    OPTION_HIGH_CONTRAST_END,
    OPTION_HIGH_CONTRAST_MIN = OPTION_HIGH_CONTRAST_OFF,

    OPTION_HIGH_CONTRAST_DEFAULT = OPTION_HIGH_CONTRAST_OFF
};


// Music Status
enum option_music_entries {
    OPTION_MUSIC_TWILIGHT,
    OPTION_MUSIC_CHILL,
    OPTION_MUSIC_UPBEAT,
    OPTION_MUSIC_OFF,

    // OPTION_MUSIC_DEFAULT = OPTION_MUSIC_OFF
    OPTION_MUSIC_DEFAULT = OPTION_MUSIC_TWILIGHT
};

// Link Status
enum option_link2p_entries {
    OPTION_LINK2P_OFF,
    OPTION_LINK2P_ON,

//  OPTION_LINK2P_DEFAULT = OPTION_LINK2P_ON
    OPTION_LINK2P_DEFAULT = OPTION_LINK2P_OFF
};


// Gamepad Filter Status
enum option_filter_diagonals_entries {
    OPTION_FILTER_DIAGONALS_OFF,
    OPTION_FILTER_DIAGONALS_ON,

    OPTION_FILTER_DIAGONALS_DEFAULT = OPTION_FILTER_DIAGONALS_ON
};

// Gamepad Hard Drop Status
enum option_hard_drop_entries {
    OPTION_HARD_DROP_ON,
    OPTION_HARD_DROP_OFF,

    OPTION_HARD_DROP_DEFAULT = OPTION_HARD_DROP_ON
};

// Must match order of pet_borders
enum option_pet_border_entries {
    OPTION_PET_BORDER_MIN,

    OPTION_PET_BORDER_LEVEL_INCREMENT = OPTION_PET_BORDER_MIN,
    OPTION_PET_BORDER_AXELOTL,
    OPTION_PET_BORDER_BEAR,
    OPTION_PET_BORDER_CAT,
    OPTION_PET_BORDER_DOG,
    OPTION_PET_BORDER_FISH,
    OPTION_PET_BORDER_FROG,
    OPTION_PET_BORDER_SNAKE,

    OPTION_PET_BORDER_MAX     = OPTION_PET_BORDER_SNAKE,
    OPTION_PET_BORDER_COUNT   = OPTION_PET_BORDER_MAX + 1,
    OPTION_PET_BORDER_DEFAULT = OPTION_PET_BORDER_LEVEL_INCREMENT,
};

#define PET_BORDER_OPTION_TO_PET_BORDER_ID(id)  (id - 1)

#define NEXT_PREV_OFF  0
#define NEXT_PREV_ON  1
#define NEXT_PREV_DEFAULT NEXT_PREV_ON

// These are offsets for where to start in frames_per_drop_LUT
// The index for them is option_difficulty_entries
// See the table above
#define SPD_ST_EASY   0
#define SPD_ST_NORMAL 1
#define SPD_ST_HARD   4
#define SPD_ST_EXPERT 6
#define SPD_ST_BEAST  8

#define BONUS_EASY   1
#define BONUS_NORMAL 1
#define BONUS_HARD   2
#define BONUS_EXPERT 3
#define BONUS_BEAST  10

// Number of tiles in a pet required to get a special-bomb
// See: spec_bomb_threshold_pettiles
#define BOMB_THR_EASY   5
#define BOMB_THR_NORMAL 6
#define BOMB_THR_HARD   7
#define BOMB_THR_EXPERT 8
#define BOMB_THR_BEAST  7

// Used to divide tiles in pet to determine number of
// crunch-ups to send to opponent *IF* the pet has met the
// spec_bomb_threshold_pettiles
//
#define VS_CRUNCH_THR  4
// OPTIONAL: different divisors for different difficulty levels
// #define VS_CRUNCH_DIV_EASY    4
// #define VS_CRUNCH_DIV_NORMAL  5
// #define VS_CRUNCH_DIV_HARD    6
// #define VS_CRUNCH_DIV_EXPERT  6
// #define VS_CRUNCH_DIV_BEAST   6

// This is predictable to the player, and that's fine :)
// Number of pieces issued until delivering a special-merge
// See: spec_merge_threshold_pieces
#define MERGE_THR_EASY   0x001F // once every 32
#define MERGE_THR_NORMAL 0x003F // once every 64
#define MERGE_THR_HARD   0x003F // once every 64
#define MERGE_THR_EXPERT 0x007F // once every 128
#define MERGE_THR_BEAST  0x007F // once every 128

#define FPD_LEVEL_MAX            40
#define FPD_LUT_LEVELS_PER_TIER  10
#define FPD_TIERS_MAX            (FPD_LEVEL_MAX / FPD_LUT_LEVELS_PER_TIER) // Level 40: FpD LUT tops out at 40 levels per difficulty setting

typedef struct settings_rec {
    uint8_t  LUT_speed_offset;
    uint8_t  preview_next_enabled;
    uint8_t  score_bonus;
    uint8_t  spec_bomb_threshold_pettiles;
    uint16_t spec_merge_threshold_pieces;
} settings_data;

extern const settings_data * p_game_settings;

typedef struct options_rec {
    int8_t type;
    int8_t difficulty;
    int8_t visual_hints;
    int8_t high_contrast;
    int8_t music;
    int8_t preview_next;
    int8_t link2p;
    int8_t hard_drop;
    int8_t filter_diagonals;
    int8_t pet_border;
    uint16_t checksum;  // Only updated when reading or writing sram
} options_rec;

extern options_rec game_options;

void options_reset_to_defaults(void);
const char * options_difficulty_abbrev_text_get(void);
uint8_t options_frames_per_drop_get(uint8_t);
void options_player_settings_apply(void);

#endif // OPTIONS_H


