#include "common.h"
#include "names/game.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void func_004CF420(void);
extern void func_004CF6D8(void);
extern void func_004CF778(void);

s32 D_0022196C = 0;
s32 D_00221970 = 0;
s32 D_00221974 = 0;
s32 D_00221978 = 0;
extern u8 D_00316CA0[];
extern u8 D_00316CB8[];
extern u8 D_00316CD0[];
extern u8 D_00316CE8[];
extern WordTable4 D_0021FAD0;

// On first use register the four blocks D_00316CA0, D_00316CB8, D_00316CD0 and
// D_00316CE8 through `gui_screen_init` (with the callbacks func_004CF420,
// func_004CF6D8, func_004CF778), each guarded by its own flag, then return word
// index of the table D_0021FAD0.
s32 func_004CF208(s32 index) {
    WordTable4 copy;
    if (D_0022196C == 0) {
        gui_screen_init(D_00316CA0, (void *)func_004CF420, (void *)func_004CF6D8,
                      (void *)func_004CF778, 0, 0);
        D_0022196C = 1;
    }
    if (D_00221970 == 0) {
        gui_screen_init(D_00316CB8, (void *)func_004CF420, (void *)func_004CF6D8,
                      (void *)func_004CF778, 0, 0);
        D_00221970 = 1;
    }
    if (D_00221974 == 0) {
        gui_screen_init(D_00316CD0, (void *)func_004CF420, (void *)func_004CF6D8,
                      (void *)func_004CF778, 0, 0);
        D_00221974 = 1;
    }
    if (D_00221978 == 0) {
        gui_screen_init(D_00316CE8, (void *)func_004CF420, (void *)func_004CF6D8,
                      (void *)func_004CF778, 0, 0);
        D_00221978 = 1;
    }
    copy = D_0021FAD0;
    return copy.f0[index];
}
