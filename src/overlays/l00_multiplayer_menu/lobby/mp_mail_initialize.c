#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 mp_mail_pool_bytes(u32, s32);
extern void *placement_new(s32, void *) __attribute__((malloc));
extern void *mp_mail_pool_initialize(void *, s32, s32);
extern void mp_mail_reset(void *);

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
    s32 size = mp_mail_pool_bytes(*at, count);

    *out = mp_mail_pool_initialize(placement_new(0x10, (void *)*at), size, count);
    *at = align_up(*at + size, 4);
}

/* Lays out two entry pools of the given capacities behind the 0x34-byte header of the block,
   resets it and returns it. */
void *mp_mail_initialize(Block *mail, s32 unused, s32 first_count, s32 second_count)
{
    u32 at = align_up((u32)mail + 0x34, 4);

    make_table(&mail->first, &at, first_count);
    make_table(&mail->second, &at, second_count);
    mp_mail_reset(mail);
    return mail;
}
