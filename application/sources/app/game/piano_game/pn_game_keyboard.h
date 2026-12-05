#ifndef PN_GAME_KEYBOARD_H
#define PN_GAME_KEYBOARD_H

#include <stdint.h>

#define PN_KEY_DO		(3)
#define PN_FLASH_TICKS	(2)
#define PN_NOTE_SOUND	(25)

struct ak_msg_t;

typedef struct {
	uint8_t cursor;
	uint8_t flash_lane;
	uint8_t flash_ticks;
} pn_keyboard_t;

extern pn_keyboard_t pn_keyboard;

void pn_game_keyboard_handle(ak_msg_t* msg);

#endif
