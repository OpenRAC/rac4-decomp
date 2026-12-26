#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 f0[2];
    u8 f2;
    u8 pad3[0x4D];
} Type2;
typedef struct {
    s16 f0;
    u8 pad2[0x42];
} Type3;
typedef struct {
    u8 f0;
    u8 pad1;
    u8 f2[10];
    s16 fC[10];
    u8 f20;
    u8 pad21[9];
    s16 f2A;
    s32 f2C;
    Type2 f30[32];
    Type3 fA30[32];
} Type1;
extern void mem_clear_even_range(void *, s32);

/* Resets the whole record: clears both 32-entry tables, marks their entries free, clears the ten slots. */
void inventory_reset(Type1 *a0)
{
    s32 i;
    s32 j;
    s32 k;
    a0->f20 = 0;
    a0->f2A = 0;
    a0->f2C = 0;
    mem_clear_even_range(a0->f30, sizeof(a0->f30));
    mem_clear_even_range(a0->fA30, sizeof(a0->fA30));
    for (i = 31; i >= 0; i--) {
        a0->f30[i].f2 = 0xFF;
    }
    for (j = 0; j < 32; j++) {
        a0->fA30[j].f0 = -1;
    }
    for (k = 0; k < 10; k++) {
        a0->f2[k] = 0;
        a0->fC[k] = 0;
    }
    a0->f0 = 1;
}
