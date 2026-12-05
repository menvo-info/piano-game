#include <string.h>
#include "screens.h"
static void view_scr_piano_game();

view_dynamic_t dyn_view_item_piano_game = {
    {
        .item_type = ITEM_TYPE_DYNAMIC,
    },
    view_scr_piano_game
};

view_screen_t scr_piano_game = {
    &dyn_view_item_piano_game, // lấy địa chỉ phần tử giao diện vừa tạo, đặt vào ô đầu tiên của mảng
    ITEM_NULL,                 // ô thứ 2 
    ITEM_NULL,                 // ô thứ 3
    .focus_item = 0,          // focus vào item[0] phần tử giao diện Piano
};

void view_scr_piano_game(){
    // TODO 1: Điền sáu tên nốt; mỗi tên có hai chữ và ký tự kết thúc '\0'.
    static const char note_names[6][4] = {
        "SOL", "LA", "SI", "DO", "RE", "MI"
    };

    // TODO 2: Điền tham số rồi bỏ // ở hai dòng dưới.
    view_render.setTextSize(1);
    for(int i=0;i<6;i++){
        if(i==3){
            view_render.fillRect(1 + i * 21, 52, 21, 12, WHITE);
            view_render.setTextColor(BLACK);
        } else {
            view_render.setTextColor(WHITE);
        }
        view_render.drawRect(1 + i * 21, 52, 21, 12, WHITE);
        int text_x = (1 + i * 21) + (21 - strlen(note_names[i]) * 6) / 2;
        view_render.setCursor(text_x, 54);
        view_render.print(note_names[i]);
    }
}

void scr_piano_game_handle(ak_msg_t* msg) {
	switch (msg->sig) {
	case SCREEN_ENTRY: {
		APP_DBG_SIG("SCREEN_ENTRY\n");
		timer_remove_attr(AC_TASK_DISPLAY_ID, AC_DISPLAY_SHOW_IDLE);
	} break;

	case AC_DISPLAY_BUTTON_MODE_LONG_PRESSED: {
		APP_DBG_SIG("AC_DISPLAY_BUTTON_MODE_LONG_PRESSED\n");
		// Giữ MODE để quay về menu.
		SCREEN_TRAN(scr_menu_game_handle, &scr_menu_game);
	} break;

	default:
		break;
	}
}
