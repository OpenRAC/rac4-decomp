#include "common.h"

extern void func_L00_005DD4A0(void *);
extern s32 func_L00_005E6058(void *, s32, s32);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern u8 *D_363038[];

/* Clears four per-hero inside flags on start, then each frame updates them for the area in the
   vars; a hero entering it gets two of its class methods called. */
void func_L05_004DD600(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 **hero_slot;
    u8 *hero;
    u8 *inside;
    u8 *flag;
    s32 i;

    switch (moby[0x20]) {
    case 0:
        i = 3;
        flag = vars + 7;
        for (; i >= 0; i--) {
            *flag = 0;
            flag--;
        }
        if (*(s32 *)vars == -1) {
            func_L00_005DD4A0(moby);
        } else {
            moby[0x30] = 0xFF;
            func_L01_00591BD8(moby, 1, -1);
        }
        break;
    case 1:
        i = 0;
        hero = D_363038[0];
        hero_slot = D_363038;
        do {
            inside = vars + 4 + i;
            if (hero != 0 && *(s32 *)(hero + 0x25CC) != 0x31 && i < 4) {
                if (func_L00_005E6058(hero + 0xA0, *(s32 *)vars, 0) == 0) {
                    *inside = 0;
                } else {
                    if (*inside == 0) {
                        (*(void (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x38))(hero);
                        (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(hero + 0x14) + 0x3C))(hero, 0, 1, 0, 1);
                    }
                    *inside = 1;
                }
            }
            hero_slot++;
            i++;
            hero = *hero_slot;
        } while (i < 10);
        break;
    }
}
