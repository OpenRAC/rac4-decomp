#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x234];
    u8 f234;
} MenuFocus;

struct Context {
    u8 pad00[0x108];
    MenuFocus *f108;
};

typedef struct {
    u8 pad00[0x85C];
    s32 f85C;
    u8 pad860[0x10200];
    s32 f10A60;
    s32 f10A64;
    u8 pad10A68[0x408];
    s32 f10E70;
    s32 f10E74;
    u8 f10E78;
    u8 f10E79;
} MenuListItem;

extern struct Context *mp_menu_manager;
extern void func_L00_007697C0(s32 action);
extern void mp_list_box_fix_scroll(MenuListItem *item);

/* Move the list selection for a menu input; returns 1 when the input was used. */
s32 func_L00_007174E8(MenuListItem *item, s32 input)
{
    MenuFocus *focus;

    item->f10A64 = item->f10A60;
    if (item->f10E79 == 1) {
        item->f10E78 = 1;
        if (input == 1) {
            if (item->f10A60 > 0) {
                func_L00_007697C0(5);
                item->f10A60--;
                mp_list_box_fix_scroll(item);
                return 1;
            }
            func_L00_007697C0(5);
            focus = mp_menu_manager->f108;
            if (focus != NULL) {
                focus->f234 = 1;
            }
        } else if (input == 2) {
            if (item->f10A60 < item->f85C - 1) {
                func_L00_007697C0(5);
                item->f10A60++;
                mp_list_box_fix_scroll(item);
                return 1;
            }
            func_L00_007697C0(5);
            focus = mp_menu_manager->f108;
            if (focus != NULL) {
                focus->f234 = 1;
            }
        } else if (input == 11) {
            item->f10A60 = item->f10A60 - (item->f10E70 - 1);
            if (item->f10A60 < 0) {
                func_L00_007697C0(5);
                item->f10A60 = 0;
            }
            mp_list_box_fix_scroll(item);
            return 1;
        } else if (input == 12) {
            item->f10A60 = item->f10A60 + (item->f10E70 - 1);
            if (item->f10A60 > item->f85C - 1) {
                func_L00_007697C0(5);
                item->f10A60 = item->f85C - 1;
            }
            mp_list_box_fix_scroll(item);
            return 1;
        }
    } else if (item->f10E78 == 0) {
        if (input == 7) {
            func_L00_007697C0(5);
            item->f10E78 = 1;
            mp_list_box_fix_scroll(item);
            return 1;
        }
    } else if (input == 7) {
        item->f10E78 = 0;
    } else if (input == 1) {
        if (item->f10A60 > 0) {
            func_L00_007697C0(5);
            item->f10A60--;
        }
        mp_list_box_fix_scroll(item);
        return 1;
    } else if (input == 2) {
        if (item->f10A60 < item->f85C - 1) {
            func_L00_007697C0(5);
            item->f10A60++;
        }
        mp_list_box_fix_scroll(item);
        return 1;
    } else if (input == 11) {
        item->f10A60 = item->f10A60 - (item->f10E70 - 1);
        if (item->f10A60 < 0) {
            func_L00_007697C0(5);
            item->f10A60 = 0;
        }
        mp_list_box_fix_scroll(item);
        return 1;
    } else if (input == 12) {
        item->f10A60 = item->f10A60 + (item->f10E70 - 1);
        if (item->f10A60 > item->f85C - 1) {
            func_L00_007697C0(5);
            item->f10A60 = item->f85C - 1;
        }
        mp_list_box_fix_scroll(item);
        return 1;
    } else if (input == 5) {
        item->f10E78 = 0;
        mp_list_box_fix_scroll(item);
        return 1;
    }
    mp_list_box_fix_scroll(item);
    return 0;
}
