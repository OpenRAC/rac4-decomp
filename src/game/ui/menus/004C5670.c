#include "common.h"
#include "names/game.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void func_004C57C0(void);
extern void func_004C5910(void);
extern void challenge_menu_update(void);

s32 D_00221894 = 0;
s32 D_00221898 = 0;
s32 D_0022189C = 0;
s32 D_002218A0 = 0;
extern u8 D_30B870[];
extern u8 D_30B888[];
extern u8 D_30B8A0[];
extern u8 D_30B8B8[];
extern WordTable4 D_0021F9D8;

// On first use register the four blocks D_30B870, D_30B888, D_30B8A0 and
// D_30B8B8 through `gui_screen_init` (with the callbacks func_004C57C0,
// func_004C5910, `challenge_menu_update`), each guarded by its own flag, then return word
// index of the table D_0021F9D8.
s32 func_004C5670(s32 index) {
    WordTable4 copy;
    if (D_00221894 == 0) {
        gui_screen_init(D_30B870, (void *)func_004C57C0, (void *)func_004C5910,
                      (void *)challenge_menu_update, 0, 0);
        D_00221894 = 1;
    }
    if (D_00221898 == 0) {
        gui_screen_init(D_30B888, (void *)func_004C57C0, (void *)func_004C5910,
                      (void *)challenge_menu_update, 0, 0);
        D_00221898 = 1;
    }
    if (D_0022189C == 0) {
        gui_screen_init(D_30B8A0, (void *)func_004C57C0, (void *)func_004C5910,
                      (void *)challenge_menu_update, 0, 0);
        D_0022189C = 1;
    }
    if (D_002218A0 == 0) {
        gui_screen_init(D_30B8B8, (void *)func_004C57C0, (void *)func_004C5910,
                      (void *)challenge_menu_update, 0, 0);
        D_002218A0 = 1;
    }
    copy = D_0021F9D8;
    return copy.f0[index];
}
