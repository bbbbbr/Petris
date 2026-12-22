// game_board_pet_borders.h

#ifndef GAME_BOARD_PET_BORDERS_H
#define GAME_BOARD_PET_BORDERS_H

#define PET_BORDER_ID_DEFAULT           0u

#define PET_BORDER_LOAD_NO_TRANSITION   1u
#define PET_BORDER_LOAD_WITH_TRANSITION 0u  // 1msec between tile loads


void pet_border_load_first(uint16_t base_tile_id);
void pet_border_load_next(void);

#endif // GAME_BOARD_PET_BORDERS_H


