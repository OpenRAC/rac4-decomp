#include "common.h"
#include "names/game.h"

extern void mem_clear_even_range(void *, u32);

typedef struct {
    u8 pad0[2];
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

/* Clears and initializes the fields and fixed-size arrays of the target structure. */
void inventory_reset(Type1 *arg0) {
    s32 i;
    s32 j;
    s32 k;

    arg0->f20 = 0;
    arg0->f2A = 0;
    arg0->f2C = 0;
    mem_clear_even_range(arg0->f30, 0xA00);
    mem_clear_even_range(arg0->fA30, 0x880);
    for (i = 0; i < 32; i++) {
        arg0->f30[i].f2 = 0xFF;
    }
    for (j = 0; j < 32; j++) {
        arg0->fA30[j].f0 = -1;
    }
    for (k = 0; k < 10; k++) {
        arg0->f2[k] = 0;
        arg0->fC[k] = 0;
    }
    arg0->f0 = 1;
}
