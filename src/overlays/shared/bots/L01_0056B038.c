#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    u8 pad4[0x4C];
} Type1;

typedef struct {
    u8 pad0[0x90];
    u8 f90;
    u8 pad91[0xF];
} Type2;

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0xC0];
    u8 fD0[0x50];
    u8 f120[0x60];
    u128 f180[4];
    u8 f1C0;
    u8 pad1C1[0x3F];
    Type2 f200[3];
    u8 f3E0;
    u8 pad3E1;
    u16 f3E2;
    u8 pad3E4[0x14];
    s32 f3F8;
    u8 pad3FC[9];
    u8 f405;
    u8 f406;
} Type3;

extern Type1 squad_stored_mobys[];
u8 D_0021E920 = 0;
u16 D_0021E928 = 0;
extern void func_L01_0056AAD8(Type3 *);
extern void func_L01_0056B1D8(Type3 *);
extern void func_L01_0056B370(Type3 *);
extern s32 moby_list_clear(void *);
extern s32 cell_list_clear(Type2 *);

/*
 * The number of zeros in front of the highest set bit of a size, counted with plzcw.
 * Hand-written on the disc: the add is the trapping addi, which GCC never emits for C, the bgtzl has a nop in its slot, two nops
 * stand behind the label, and the sequence is kept although nothing uses its result.
 */
static __inline__ s32 leading_zeros(s32 x) {
    s32 r;
    __asm__ __volatile__(
        "lui $9, 0x7FFF\n"
        "lui $8, 0x8000\n"
        "and $8, $8, %1\n"
        "and $9, $9, %1\n"
        "plzcw %0, $9\n"
        "nop\n"
        ".set noreorder\n"
        "bgtzl $8, 1f\n"
        "nop\n"
        "addi %0, %0, 1\n"
        "1:\n"
        "nop\n"
        "nop\n"
        ".set reorder" : "=r"(r) : "0"(x) : "$8", "$9");
    return r;
}

/* Whether the channel has its first handle; -1 is none. */
static __inline__ s32 in_use(Type3 *channel) {
    return ~channel->f4 != 0;
}

/* The other truth value. */
static __inline__ s32 inverse(s32 x) {
    return x ^ 1;
}

/* Resets a sound channel: both handles unless they agree, its two timers, positions and three mixers; the first call
   also clears the table of 0x80 voices. */
void func_L01_0056B038(Type3 *channel) {
    s32 i;
    s32 used;
    u128 *quad;

    if (channel != 0) {
        func_L01_0056B370(channel);
        channel->f2 = 0;
        used = in_use(channel);
        if (channel->f8 != -1 ? inverse(used) : used) {
            channel->f4 = -1;
            channel->f8 = -1;
        }
        func_L01_0056B1D8(channel);
        channel->fC = 0;
        moby_list_clear(channel->fD0);
        moby_list_clear(channel->f120);
        quad = channel->f180;
        for (i = 3; i >= 0; i--) {
            *quad++ = 0;
        }
        channel->f1C0 = 0;
        func_L01_0056AAD8(channel);
        cell_list_clear(&channel->f200[0]);
        channel->f200[0].f90 = 8;
        cell_list_clear(&channel->f200[1]);
        channel->f200[1].f90 = 8;
        cell_list_clear(&channel->f200[2]);
        channel->f200[2].f90 = 8;
        channel->f3E0 = 0;
        channel->f3F8 = 0;
        channel->f3E2 = ++D_0021E928;
        channel->f405 = 0;
        channel->f406 = 0;
        if (D_0021E920 == 0) {
            D_0021E920 = 1;
            for (i = 0x7F; i >= 0; i--) {
                squad_stored_mobys[i].f0 = 0;
            }
        }
        leading_zeros(0xFB0);
    }
}
