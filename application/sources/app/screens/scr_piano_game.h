#ifndef SCR_PIANO_GAME_H
#define SCR_PIANO_GAME_H

#include "view_item.h"

#define PN_KEY_X0		(1)
#define PN_KEY_W		(21)
#define PN_KEY_Y		(52)
#define PN_KEY_H		(12)
#define PN_KEY_TEXT_Y	(54)
#define PN_KEY_FLASH_Y	(50)
#define PN_TEXT_SIZE	(1)
#define PN_TEXT_CHAR_W	(6)
#define PN_TITLE_X		(0)
#define PN_TITLE_Y		(0)

struct ak_msg_t;

enum {
	PN_MODE_SONG,
	PN_MODE_FREE,
};

extern uint8_t pn_game_mode;
extern view_screen_t scr_piano_game;

void scr_piano_game_handle(ak_msg_t* msg);

#endif
