#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Slot {
    u8 pad0[0x40];
    u8 x40;
    u8 pad41[0x9B];
    u8 xDC;
    u8 padDD[0x103];
} Slot;

typedef struct Ent {
    u8 pad0[0x1A8];
    s32 x1A8;
    u8 pad1AC[0x414];
} Ent;

typedef struct Obj {
    u8 pad0[0x264];
    s32 pad[4];
    s32 skin[4];
    u8 pad284[0x10];
    u8 ready[4];
} Obj;

extern Slot mp_profiles[];
extern Ent main_pad[];
extern s32 D_004ECA40[];
extern s32 D_004ECA70[];

s32 func_L00_00769670(u8 *);
void *libc_memset(void *, s32, unsigned int);
void func_L00_007697C0(s32);
void func_L00_0071BC38(s32, s32);

/* Lets each joined player who is not ready step their skin choice left or right, wrapping and
   skipping taken or locked skins. */
void func_L00_0074C608(Obj *menu) {
    s32 taken[64];
    s32 skin_count;
    s32 i;
    s32 k;
    u32 j;
    s32 step;
    s32 buttons;
    Slot *p;
    Ent *pad;

    skin_count = func_L00_00769670((u8 *)menu);
    libc_memset(taken, 0, 0x100);
    for (k = 0; k < 5; k++) {
        taken[D_004ECA70[k]] = 1;
    }
    for (i = 0; i < 5; i++) {
        for (k = 0; k < 0xF00; k += 0x1E0) {
            p = (Slot *)((u8 *)mp_profiles + k);
            if (p->xDC != 0 && (p->x40 & D_004ECA40[i]) != 0) {
                taken[D_004ECA70[i]] = 0;
            }
        }
    }
    for (j = 0; j < 4; j++) {
        if (~menu->pad[j] == 0 || menu->ready[j] != 0) {
            continue;
        }
        pad = &main_pad[menu->pad[j]];
        buttons = pad->x1A8;
        if (buttons & 0x8000) {
            step = -1;
        } else if (buttons & 0x2000) {
            step = 1;
        } else {
            step = 0;
        }
        if (step != 0) {
            func_L00_007697C0(0x57);
            do {
                menu->skin[j] += step;
                if (menu->skin[j] < 0) {
                    menu->skin[j] += skin_count;
                }
                menu->skin[j] %= skin_count;
            } while (taken[menu->skin[j]] == 1);
            func_L00_0071BC38(menu->skin[j], j);
        }
    }
}
