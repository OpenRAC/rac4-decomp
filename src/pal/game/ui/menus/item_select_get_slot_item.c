#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 squad_item_is_owned(s32);
extern s32 item_select_get_split_screen_weapon(s32);
extern s32 item_select_slot_items[];

s32 item_select_slot_items_initialized = 0;

/* Lazily initialise the eight-entry category map. */
s32 item_select_get_slot_item(s32 arg0)
{
    s32 value;
    s32 two;
    s32 three;
    s32 six;
    s32 seven;
    s32 eight;
    s32 nine;
    s32 one;
    s32 *table;

    if (arg0 < 8) {
        value = 4;
        if (squad_item_is_owned(5) != 0) {
            value = 5;
        }
        if (item_select_slot_items_initialized == 0) {
            two = 2;
            three = 3;
            six = 6;
            seven = 7;
            eight = 8;
            nine = 9;
            one = 1;
            table = item_select_slot_items;
            table[7] = nine;
            table[2] = three;
            table[3] = value;
            table[4] = six;
            table[5] = seven;
            table[6] = eight;
            table[1] = two;
            item_select_slot_items[0] = one;
            item_select_slot_items_initialized = one;
        }
        return item_select_slot_items[arg0];
    }
    return item_select_get_split_screen_weapon(arg0);
}
