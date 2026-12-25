#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Entry1A4 {
    char pad0[0x18C];
    s32 selected;
    char pad190[0x14];
} Entry1A4;

typedef struct Type78 Type78;
struct Type78 {
    char pad0[4];
    u8 locked;
    char pad5[0x13];
    void (*change)(Type78 *, s32);
    char pad1C[0x5C];
};

extern Entry1A4 cheat_menu_screens[];
extern Type78 D_003D95C8[];
extern s32 gui_context_current(void);
extern s32 func_004983E8(s32);
extern void func_00497980(s32);
extern void func_0049B208(s32);
extern void func_004D0C18(s32);
extern void func_004D0E78(void);

/* Handles the buttons on the cheat menu: left, right and confirm call the selected option's
   handler unless it is locked, up and down move, cancel and action 13 close. */
void func_004D0D48(void) {
    s32 flag = 0;
    s32 id = gui_context_current();
    Entry1A4 *e = &cheat_menu_screens[id];
    Type78 *t;

    switch (func_004983E8(6)) {
    case 7:
        t = &D_003D95C8[e->selected];
        if (t->locked != 0) {
            goto busy;
        }
        D_003D95C8[e->selected].change(t, 1);
        func_00497980(0x10);
        break;
    case 1:
    case 8:
        t = &D_003D95C8[e->selected];
        if (t->locked != 0) {
            goto busy;
        }
        D_003D95C8[e->selected].change(t, 0);
        func_00497980(0x10);
        break;
    busy:
        func_00497980(4);
        break;
    case 2:
        func_0049B208(id);
        break;
    case 5:
        flag = 1;
    case 6:
        func_004D0C18(flag);
        break;
    case 13:
        func_004D0E78();
        break;
    }
}
