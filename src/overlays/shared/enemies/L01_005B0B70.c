/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
} Moby;

typedef struct {
    u8 pad0[0x15];
    u8 f15;
    u8 f16;
    u8 f17;
    u8 pad18[0x44 - 0x18];
    s32 f44;
    s32 f48;
    s16 f4C;
    s16 f4E;
} Info;

extern Info *func_00476660(Moby *);

void func_L01_005B0B70(Moby *moby, s32 kind, s32 mode, s32 value, s32 sound, s32 low, s32 high, s32 slot, s32 last) STACK_ARGS;

/* Sets the fields of a moby's extra block (0x44 is made of the two halves low and high) and clears its flag 2. */
void func_L01_005B0B70(Moby *moby, s32 kind, s32 mode, s32 value, s32 sound, s32 low, s32 high, s32 slot, s32 last) {
    Info *info = func_00476660(moby);

    if (info != 0) {
        moby->flags &= ~2;
        info->f15 = kind;
        info->f17 = mode;
        info->f48 = value;
        info->f4C = sound;
        info->f4E = last;
        info->f44 = (low & 0xFFFF) | (high << 16);
        info->f16 = slot;
    }
}
