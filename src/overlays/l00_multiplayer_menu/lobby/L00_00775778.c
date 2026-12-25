#include "common.h"

extern s32 func_L00_007755B0(u32, s32);
extern void *func_0015DB80(s32, void *) __attribute__((malloc));
extern void *func_L00_007755C0(void *, s32, s32);
extern void func_L00_00775868(void *);

typedef struct {
    u8 pad0[8];
    void *first;
    u8 padC[0x14];
    void *second;
    u8 pad24[0x10];
} Block;

static __inline__ u32 align_up(u32 value, u32 alignment)
{
    u32 rest = value % alignment;

    if (rest != 0) {
        value += alignment - rest;
    }
    return value;
}

/* Makes a table at the running address, which then moves on behind it. */
static __inline__ void make_table(void **out, u32 *at, s32 count)
{
    s32 size = func_L00_007755B0(*at, count);

    *out = func_L00_007755C0(func_0015DB80(0x10, (void *)*at), size, count);
    *at = align_up(*at + size, 4);
}

/* Lays out two entry pools of the given capacities behind the 0x34-byte header of the block,
   resets it and returns it. */
void *func_L00_00775778(Block *mail, s32 unused, s32 first_count, s32 second_count)
{
    u32 at = align_up((u32)mail + 0x34, 4);

    make_table(&mail->first, &at, first_count);
    make_table(&mail->second, &at, second_count);
    func_L00_00775868(mail);
    return mail;
}
