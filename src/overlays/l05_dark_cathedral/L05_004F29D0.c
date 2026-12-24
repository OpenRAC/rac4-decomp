#include "common.h"

extern s32 func_00472560(s32);
extern f32 func_004756D0(f32, f32, f32);

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
} SlotParams;

typedef struct {
    u8 *mobs[16];
    s32 count;
} MobList;

extern SlotParams D_003A72C0[];

void func_L05_004F29D0(void *arg0) {
    u8 *pvar = *(u8 **)((u8 *)arg0 + 0xAC);
    s32 pad[12];
    s32 mask;
    s32 avail;
    u8 *group;
    MobList *ml;
    s32 count;
    u8 **list;
    s32 pick;
    s32 i;
    s32 j;
    SlotParams *sp;

    (void)pad;

    if (*(u8 *)(pvar + 0x47E) == 0xFF) {
        mask = 0xF;
        avail = 4;
        group = *(u8 **)(pvar + 0x3C0);
        if (group != 0) {
            ml = (MobList *)(group + 0xD0);
            for (i = 0; i < ml->count; i++) {
                u8 *mob = ml->mobs[i];
                if (mob != 0 && mob != (u8 *)arg0 && *(s16 *)(mob + 0xBC) == 0x2123) {
                    if (*(u8 *)(*(u8 **)(mob + 0xAC) + 0x47E) != 0xFF) {
                        s32 s = *(u8 *)(*(u8 **)(mob + 0xAC) + 0x47E);
                        if ((mask >> s) & 1) {
                            avail--;
                            mask &= ~(1 << s);
                        }
                    }
                }
            }
        }

        if (avail != 0) {
            pick = func_00472560(avail);
            for (j = 0; j < 4; j++) {
                if ((mask >> j) & 1) {
                    pick--;
                    if (pick < 0) {
                        *(u8 *)(pvar + 0x47E) = (u8)j;
                        break;
                    }
                }
            }
        } else {
            *(u8 *)(pvar + 0x47E) = (u8)func_00472560(4);
        }
    }

    sp = &D_003A72C0[*(u8 *)(pvar + 0x47E)];
    *(f32 *)(pvar + 0x454) = func_004756D0(12.0f, 15.0f, sp->f8);
    *(f32 *)(pvar + 0x458) = func_004756D0(-0.5235987901687622f, 0.5235987901687622f, sp->f0);
    *(f32 *)(pvar + 0x45C) = func_004756D0(0.03490658476948738f, 0.1745329201221466f, sp->f4);
}
