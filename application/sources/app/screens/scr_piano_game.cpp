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
    for(int i=0;i<6;i++){
        view_render.drawRect(1 + i * 21, 52, 21, 12, WHITE);
    }
}

void scr_piano_game_handle(ak_msg_t* msg){
    switch(msg->sig){
        case SCREEN_ENTRY:
            timer_remove_attr(AC_TASK_DISPLAY_ID, AC_DISPLAY_SHOW_IDLE);
            break;
        
        default:
            break;
    }
}