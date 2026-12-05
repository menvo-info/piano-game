#include "pn_game_keyboard.h"
#include "pn_game_data.h"
#include "app.h"
#include "app_dbg.h"
#include "buzzer.h"

pn_keyboard_t pn_keyboard;

void pn_game_keyboard_handle(ak_msg_t* msg) {
	switch (msg->sig) {
	case PN_GAME_KEYBOARD_SETUP: {
		APP_DBG_SIG("PN_GAME_KEYBOARD_SETUP\n");
		pn_keyboard.cursor = PN_KEY_DO;
		pn_keyboard.flash_lane = PN_KEY_DO;
		pn_keyboard.flash_ticks = 0;
	} break;

	case PN_GAME_KEYBOARD_LEFT: {
		APP_DBG_SIG("PN_GAME_KEYBOARD_LEFT\n");
		pn_keyboard.cursor = (pn_keyboard.cursor == 0) ? PN_NUM_KEYS - 1 : pn_keyboard.cursor - 1;
	} break;

	case PN_GAME_KEYBOARD_RIGHT: {
		APP_DBG_SIG("PN_GAME_KEYBOARD_RIGHT\n");
		pn_keyboard.cursor = (pn_keyboard.cursor == PN_NUM_KEYS - 1) ? 0 : pn_keyboard.cursor + 1;
	} break;

	case PN_GAME_KEYBOARD_FREE_HIT: {
		APP_DBG_SIG("PN_GAME_KEYBOARD_FREE_HIT\n");
		if (!settingdata.silent) {
			BUZZER_Enable(pn_game_key_frequency(pn_keyboard.cursor), PN_NOTE_SOUND);
		}
		pn_keyboard.flash_lane = pn_keyboard.cursor;
		pn_keyboard.flash_ticks = PN_FLASH_TICKS;
	} break;

	case PN_GAME_KEYBOARD_UPDATE: {
		APP_DBG_SIG("PN_GAME_KEYBOARD_UPDATE\n");
		if (pn_keyboard.flash_ticks > 0) {
			pn_keyboard.flash_ticks--;
		}
	} break;

	default:
		break;
	}
}
