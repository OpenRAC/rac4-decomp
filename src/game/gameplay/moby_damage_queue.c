#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q v0;
    s32 attacker;
    s32 flags;
    u8 b18;
    u8 reaction;
    u16 h1A;
    f32 damage;
    s32 w20;
    f32 f24;
    s32 w28;
} DamageRecord;

typedef struct {
    vu0_q v0;
    vu0_q push;
    s32 attacker;
    s32 flags;
    u8 b28;
    u8 reaction;
    u16 h2A;
    f32 damage;
    s32 w30;
    f32 f34;
    s32 w38;
    u8 *victim;
} QueuedDamage;

typedef struct {
    u8 pad[0x14];
    s32 next;
} DamageQueue;

extern DamageQueue coll_hit;
extern QueuedDamage damage_queue[];

/* Queues a damage record against a moby in the 64-entry ring, merging with its pending record. */
void moby_damage_queue(u8 *moby, DamageRecord *info) {
    s32 slot = coll_hit.next;
    s32 flags = 0;
    QueuedDamage *entry;
    QueuedDamage *pending;

    if (moby[0x2C] != 255) {
        pending = &damage_queue[moby[0x2C]];
        if (pending->victim == moby) {
            if (pending->damage > info->damage) {
                pending->flags |= info->flags;
                return;
            }
            flags = pending->flags;
        }
    }
    entry = &damage_queue[slot];
    qzero_r(&entry->v0);
    damage_queue[slot].push = info->v0;
    entry->flags = info->flags | flags;
    entry->attacker = info->attacker;
    entry->b28 = info->b18;
    entry->reaction = info->reaction;
    entry->h2A = info->h1A;
    entry->damage = info->damage;
    entry->f34 = info->f24;
    entry->w30 = info->w20;
    entry->victim = moby;
    entry->w38 = info->w28;
    moby[0x2C] = slot;
    coll_hit.next = (slot + 1) & 63;
}
