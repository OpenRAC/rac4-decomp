#include "common.h"

typedef int s128 __attribute__((mode(TI)));
extern s32 func_0048F308(void);
extern s32 func_L00_005F1208(s128, s32);
extern u8 *D_003660F8_[];

/* Returns 1 if the carrier should start: a global check passes, or a player is inside the volume
   numbered at pvar+0x154, probably. */
s32 func_L01_0048AD90(void *unused, u8 *vars) {
    s32 i;
    u8 **p;
    u8 *hero;

    if (func_0048F308() != 0) {
        return 1;
    }

    if (*(s32 *)(vars + 0x154) != -1) {
        i = 0;
        p = D_003660F8_;
        hero = *p;
        do {
            if ((hero != 0) &&
                (func_L00_005F1208(*(s128 *)(hero + 0xA0), *(s32 *)(vars + 0x154)) != 0)) {
                return 1;
            }
            p++;
            i++;
            hero = *p;
        } while (i < 10);
    }
    return 0;
}
