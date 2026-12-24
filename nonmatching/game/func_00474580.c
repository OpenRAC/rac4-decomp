/* Not matching yet: SIZE ours 300 / disc 316 (tools/try_func.py func_00474580 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q push;
    s32 attacker;
    s32 flags;
    u8 b28;
    u8 pad29[3];
    f32 damage;
    s32 hasPush;
    f32 f34;
    s32 f38;
    u8 *victim;
} Entry;

typedef struct {
    u8 pad0[0x14];
    s32 next;
} Result;

extern Result D_00242340;
extern Entry D_002423C0[];

static __inline__ f32 len_of(vu0_q *saved, vu0_q *second, vu0_q sum) {
    vu0_q root;
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(*saved) : "j"(sum));
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    *second = root;
    return vu0_read_x(root);
}

// Queue a damage event on a moby: merge it into the moby's pending entry, or take the next entry.
void func_00474580(u8 *moby, s32 attacker, s32 hitFlags, vu0_q position, vu0_q push, f32 damage) {
    union { vu0_q v; f32 f[4]; } saved, second;
    s32 slot = D_00242340.next;
    s32 flags = 0;
    Entry *entry;
    Entry *pending;
    if (moby[0x2C] != 0xFF) {
        pending = &D_002423C0[moby[0x2C]];
        if (pending->victim == moby) {
            if (damage < pending->damage) {
                pending->flags |= hitFlags;
                return;
            }
            flags = pending->flags;
        }
    }
    entry = &D_002423C0[slot];
    entry->flags = hitFlags | flags;
    entry->attacker = attacker;
    entry->b28 = 0;
    entry->victim = moby;
    entry->f34 = entry->damage = damage;
    entry->f38 = 0;
    if (0.0001f < len_of(&saved.v, &second.v, vu0_dot_xyz(push, push))) {
        D_002423C0[slot].hasPush = 1;
    } else {
        D_002423C0[slot].hasPush = 0;
    }
    D_002423C0[slot].position = position;
    D_002423C0[slot].push = push;
    moby[0x2C] = slot;
    D_00242340.next = (slot + 1) & 63;
}
