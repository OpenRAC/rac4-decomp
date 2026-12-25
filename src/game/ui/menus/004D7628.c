#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"

typedef void (*Fn_004D7628)(s32);

extern void func_0045DE88(void);
extern s32 ui_list_update(void *);
extern void func_004D7738(void);
extern void func_004D78F0(void);
extern void func_004D7BC0(void);
extern void func_005014B0(s32 a0);
extern s32 gui_context_current(void);
extern u8 D_0031E898[];
extern s32 D_0021FC14;

/* Per-frame update of the current player's leaderboard screen: runs its state and dirty bits,
   and on the first frame calls the hook found for record 0x26CA with the player's rank. */
void func_004D7628(s32 screen) {
    u8 *page;
    s32 state;
    Fn_004D7628 *hook;

    page = D_0031E898 + gui_context_current() * 0x528;
    state = *(s32 *)page;
    switch (state) {
    case 0:
        *(s32 *)page = 2;
        break;
    case 1:
        func_0045DE88();
        func_005014B0(screen);
        break;
    case 2:
        func_004D7738();
        break;
    }
    if (*(s32 *)(page + 4) & 1) {
        func_004D7BC0();
    }
    ui_list_update(page + 0x4BC);
    if (*(s32 *)(page + 4) & 2) {
        func_004D78F0();
    }
    if (state == 0) {
        hook = class_vtable_get(0x26CA, 0, 4);
        if (hook != 0) {
            if (*hook != 0) {
                (*hook)(D_0021FC14);
            }
        }
    }
}
