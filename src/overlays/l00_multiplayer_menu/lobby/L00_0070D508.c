#include "common.h"
#include "names/level_00.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    char pad[0x20];
} Type1;

extern Type1 mp_lobby_slots[];

/* Sums f8 over the five entries whose f0 is not -1. */
s32 func_L00_0070D508(void) {
    Type1 *p;
    s32 sum;

    sum = 0;
    p = mp_lobby_slots;
    do {
        if (p->f0 != -1) {
            sum += p->f8;
        }
        p++;
    } while ((s32)p < (s32)(mp_lobby_slots + 5));
    return sum;
}
