#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    void (*f0)(s32, s32, s32);
    s32 f4;
    s32 (*f8)(void);
} Callback;

extern void func_0045CA60(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_0045DE00(void);
extern void func_0046A290(s32 arg0);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern void func_00497EB8(s32 arg0, s32 arg1);
extern void func_0049B0D8(s32 arg0);
extern void func_0049C4B0(s32 slot, s32 offset, s32 id, s32 mode);
extern void func_004BD408(void);
extern s32 gui_context_current(void);
extern s32 func_0054AB78(s32 arg0);

extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 challenge_menu_level;
extern s32 D_221820;
extern u8 D_30A6F0[];

// Dispatches the selected item action for the active slot in D_30A6F0 or cancels via func_0049B0D8.
void func_004BB150(void) {
    s32 slot;
    u8 *ent;
    u8 *list;
    s32 idx;
    s32 cur;
    s32 raw;
    s32 target;
    u8 *item;
    s32 val;
    Callback *cb;

    func_0045DE00();
    slot = gui_context_current();
    ent = D_30A6F0 + slot * 0x534;
    *(s32 *)(ent + 4) = 0;
    func_0049C4B0(slot, 0, D_221820, 0);
    func_004BD408();
    if (*(u8 *)(ent + 0xC) != 0) {
        list = ent + 0x4C8;
        idx = *(s32 *)(list + 0x54);
        raw = func_0054AB78(challenge_menu_level);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            target = raw + 0x14;
        } else {
            target = raw;
        }
        cur = idx;
        if (cur < 0) {
            cur = *(s32 *)(list + 0x54);
        }
        if (cur < 0) {
            item = 0;
        } else {
            item = *(u8 **)(list + 0x34) + cur * 0x18;
        }
        val = *(s32 *)(*(u8 **)(item + 8) + 4);
        if (current_level != target) {
            cb = (Callback *)class_vtable_get(0x208A, 0, 0x14);
            if (cb == 0) {
                cb = (Callback *)class_vtable_get(0x2766, 0, 0x14);
            }
            if (cb != 0 && cb->f0 != 0 && cb->f8 != 0 && cb->f8() != 0) {
                cb->f0(target, val, 1);
            } else {
                func_0045CA60(target, 1, val);
            }
        } else {
            func_0046A290(val);
        }
        func_00497EB8(slot, 0);
    } else {
        func_0049B0D8(slot);
    }
}
