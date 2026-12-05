#ifndef PN_GAME_DATA_H
#define PN_GAME_DATA_H

#include <stdint.h>

#define PN_NUM_KEYS	(6)

uint16_t pn_game_key_frequency(uint8_t lane);
const char* pn_game_key_name(uint8_t lane);

#endif
