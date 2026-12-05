#include "scr_piano_game.h"

#include "screens.h"
#include "game/piano_game/pn_game_data.h"
#include "game/piano_game/pn_game_keyboard.h"

static void view_scr_piano_game();

uint8_t pn_game_mode = PN_MODE_SONG;

view_dynamic_t dyn_view_item_piano_game = {
	{
		.item_type = ITEM_TYPE_DYNAMIC,
	},
	view_scr_piano_game
};

view_screen_t scr_piano_game = {
	&dyn_view_item_piano_game,
	ITEM_NULL,
	ITEM_NULL,
	.focus_item = 0,
};

static void view_scr_piano_game() {
	const bool free_play = pn_game_mode == PN_MODE_FREE;
	const uint8_t cursor = free_play ? pn_keyboard.cursor : PN_KEY_DO;

	view_render.setTextSize(PN_TEXT_SIZE);
	view_render.setTextColor(WHITE);
	if (free_play) {
		static const char title[] = "FREE PLAY";
		view_render.setCursor(PN_TITLE_X, PN_TITLE_Y);
		view_render.print(title);
	}

	for (uint8_t lane = 0; lane < PN_NUM_KEYS; lane++) {
		const int16_t x = PN_KEY_X0 + lane * PN_KEY_W;
		const bool selected = lane == cursor;
		if (selected) {
			view_render.fillRect(x, PN_KEY_Y, PN_KEY_W, PN_KEY_H, WHITE);
		}
		else {
			view_render.drawRect(x, PN_KEY_Y, PN_KEY_W, PN_KEY_H, WHITE);
		}

		if (free_play && pn_keyboard.flash_ticks > 0 && pn_keyboard.flash_lane == lane) {
			view_render.drawFastHLine(x, PN_KEY_FLASH_Y, PN_KEY_W, WHITE);
		}

		const char* name = pn_game_key_name(lane);
		const int16_t text_x = x + (PN_KEY_W - strlen(name) * PN_TEXT_CHAR_W) / 2;
		view_render.setTextColor(selected ? BLACK : WHITE);
		view_render.setCursor(text_x, PN_KEY_TEXT_Y);
		view_render.print(name);
	}
}

static void pn_game_stop() {
	timer_remove_attr(AC_TASK_DISPLAY_ID, PN_GAME_TIME_TICK);
}

void scr_piano_game_handle(ak_msg_t* msg) {
	switch (msg->sig) {
	case SCREEN_ENTRY: {
		APP_DBG_SIG("SCREEN_ENTRY\n");
		timer_remove_attr(AC_TASK_DISPLAY_ID, AC_DISPLAY_SHOW_IDLE);
		if (pn_game_mode == PN_MODE_FREE) {
			task_post_pure_msg(PN_GAME_KEYBOARD_ID, PN_GAME_KEYBOARD_SETUP);
			timer_set(AC_TASK_DISPLAY_ID, PN_GAME_TIME_TICK,
					  PN_GAME_TIME_TICK_INTERVAL, TIMER_PERIODIC);
		}
	} break;

	case AC_DISPLAY_BUTTON_DOWN_PRESSED: {
		APP_DBG_SIG("AC_DISPLAY_BUTTON_DOWN_PRESSED\n");
		if (pn_game_mode == PN_MODE_FREE) {
			task_post_pure_msg(PN_GAME_KEYBOARD_ID, PN_GAME_KEYBOARD_LEFT);
		}
	} break;

	case AC_DISPLAY_BUTTON_UP_PRESSED: {
		APP_DBG_SIG("AC_DISPLAY_BUTTON_UP_PRESSED\n");
		if (pn_game_mode == PN_MODE_FREE) {
			task_post_pure_msg(PN_GAME_KEYBOARD_ID, PN_GAME_KEYBOARD_RIGHT);
		}
	} break;

	case AC_DISPLAY_BUTTON_MODE_PRESSED: {
		APP_DBG_SIG("AC_DISPLAY_BUTTON_MODE_PRESSED\n");
		if (pn_game_mode == PN_MODE_FREE) {
			task_post_pure_msg(PN_GAME_KEYBOARD_ID, PN_GAME_KEYBOARD_FREE_HIT);
		}
	} break;

	case PN_GAME_TIME_TICK: {
		APP_DBG_SIG("PN_GAME_TIME_TICK\n");
		if (pn_game_mode == PN_MODE_FREE) {
			task_post_pure_msg(PN_GAME_KEYBOARD_ID, PN_GAME_KEYBOARD_UPDATE);
		}
	} break;

	case AC_DISPLAY_BUTTON_MODE_LONG_PRESSED: {
		APP_DBG_SIG("AC_DISPLAY_BUTTON_MODE_LONG_PRESSED\n");
		pn_game_stop();
		SCREEN_TRAN(scr_menu_game_handle, &scr_menu_game);
	} break;

	default:
		break;
	}
}
