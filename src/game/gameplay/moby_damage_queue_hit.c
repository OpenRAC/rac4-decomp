/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x2C];
    u8 slot;
} Moby;

typedef struct {
    vu0_q position;
    vu0_q push;
    s32 attacker;
    s32 flags;
    u8 b28;
    u8 pad29[3];
    f32 damage;
    s32 hasPush;
    f32 original;
    s32 w38;
    Moby *victim;
} Entry;

typedef struct {
    u8 pad0[0x14];
    s32 next;
} Result;

extern Result D_00239740;
extern Entry damage_queue[64];

/* The length of the push, kept with the sum it came from. */
static __inline__ f32 push_length(vu0_q push)
{
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(push), vu0_ones()), saved));
}

/* Queues a damage entry for the moby, merging with its pending one when the new hit is weaker. */
void moby_damage_queue_hit(Moby *moby, s32 attacker, s32 hitFlags, vu0_q position, vu0_q push, f32 damage)
{
    s32 slot = D_00239740.next;
    s32 flags = 0;
    Entry *pending;

    if (moby->slot != 0xFF) {
        pending = &damage_queue[moby->slot];
        if (pending->victim == moby) {
            if (damage < pending->damage) {
                pending->flags |= hitFlags;
                return;
            }
            flags = pending->flags;
        }
    }
    damage_queue[slot].flags = hitFlags | flags;
    damage_queue[slot].attacker = attacker;
    damage_queue[slot].b28 = 0;
    damage_queue[slot].victim = moby;
    damage_queue[slot].original = damage_queue[slot].damage = damage;
    damage_queue[slot].w38 = 0;
    if (push_length(push) > 0.0001f) {
        damage_queue[slot].hasPush = 1;
    } else {
        damage_queue[slot].hasPush = 0;
    }
    damage_queue[slot].position = position;
    damage_queue[slot].push = push;
    moby->slot = slot;
    D_00239740.next = (slot + 1) & 63;
}
