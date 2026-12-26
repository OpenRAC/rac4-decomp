#include "common.h"
#include "names/levels.h"

extern s16 mp_map_level_by_index(int arg0);

#define OBJ_PTR(p, off) (*(void **)((u8 *)(p) + (off)))
#define OBJ_U8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define OBJ_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define CALL_M(o, m, a1) ((*(void (**)(void *, s32))((u8 *)OBJ_PTR(o, 0x58) + (m)))((o), (a1)))

// Updates the five sub-objects at 0xC0, 0xC4, 0xC8, 0xCC and 0xD0 from their flag and state fields.
void game_filter_menu_show_filter(void *menu) {
    void *methods;
    s32 value;

    if (OBJ_U8(menu, 0x3B4) != 0) {
        value = OBJ_S32(menu, 0x3BC);
        if (value == 0) {
            CALL_M(OBJ_PTR(menu, 0xC0), 0xA4, 1);
        } else if (value == 3) {
            CALL_M(OBJ_PTR(menu, 0xC0), 0xA4, 2);
        } else if (value == 4) {
            CALL_M(OBJ_PTR(menu, 0xC0), 0xA4, 3);
        } else if (value == 1) {
            CALL_M(OBJ_PTR(menu, 0xC0), 0xA4, 4);
        } else if (value == 2) {
            CALL_M(OBJ_PTR(menu, 0xC0), 0xA4, 5);
        }
    } else {
        CALL_M(OBJ_PTR(menu, 0xC0), 0xA4, 0);
    }

    if (OBJ_U8(menu, 0x39C) != 0) {
        methods = OBJ_PTR(OBJ_PTR(menu, 0xC4), 0x58);
        value = mp_map_level_by_index(OBJ_S32(menu, 0x3A4));
        (*(void (**)(void *, s32))((u8 *)methods + 0xA4))(OBJ_PTR(menu, 0xC4), value);
    } else {
        CALL_M(OBJ_PTR(menu, 0xC4), 0xA4, 0);
    }

    if (OBJ_U8(menu, 0x570) != 0) {
        if (OBJ_S32(menu, 0x578) == 0) {
            CALL_M(OBJ_PTR(menu, 0xC8), 0xA4, 1);
        } else {
            CALL_M(OBJ_PTR(menu, 0xC8), 0xA4, 2);
        }
    } else {
        CALL_M(OBJ_PTR(menu, 0xC8), 0xA4, 0);
    }

    if (OBJ_U8(menu, 0x3A8) != 0) {
        CALL_M(OBJ_PTR(menu, 0xCC), 0xD4, OBJ_S32(menu, 0x3B0));
    } else {
        CALL_M(OBJ_PTR(menu, 0xCC), 0xD4, 0);
    }

    if (OBJ_U8(menu, 0x6A8) != 0) {
        if (OBJ_S32(menu, 0x6B0) == 0) {
            CALL_M(OBJ_PTR(menu, 0xD0), 0xA4, 0);
        } else {
            CALL_M(OBJ_PTR(menu, 0xD0), 0xA4, 1);
        }
    } else {
        CALL_M(OBJ_PTR(menu, 0xD0), 0xA4, 0);
    }
}
