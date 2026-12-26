#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct SquadTask SquadTask;
struct SquadTask {
    u8 pad0[0x14];
    s32 assigned_member;
    s32 score;
    SquadTask *next_task;
    void *encounter;
    u32 serial;
    f32 x;
    f32 y;
};
typedef struct SpawnWave {
    u8 pad0[0x1A8];
    SquadTask *first_task;
    struct SpawnWave *next_wave;
    u8 pad1B0[0x1BC - 0x1B0];
    f32 x;
    f32 y;
} SpawnWave;
typedef struct MobyView MobyView;
struct MobyView {
    u8 pad0[0x10];
    f32 position_x;
    f32 position_y;
    u8 pad18[0x28 - 0x18];
    MobyView *next_moby;
    u8 pad2C[0xAC - 0x2C];
    SquadTask *task;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
};
typedef struct {
    u8 pad0[0x3EC];
    SquadTask *first_task;
    SpawnWave *first_wave;
    s32 area;
} Encounter;

extern struct { MobyView *v; } moby_active_list_head;
struct { u16 n; } encounter_task_next_serial = { 0xFFFF };
extern s32 cuboid_contains_point(void *, s32, s32);

/* Collects the matching objects into the owner's sorted lists, ordered by height within their zone. */
void encounter_collect_tasks(Encounter *owner)
{
    MobyView *obj;
    s32 kind;

    if (owner == 0) {
        return;
    }
    owner->first_task = 0;
    obj = moby_active_list_head.v;
    if (obj == 0) {
        return;
    }
    kind = 0x210C;
    do {
        if (obj->class_id == kind && cuboid_contains_point(&obj->position_x, owner->area, 0)) {
            SquadTask *item = obj->task;
            SpawnWave *zone;
            SpawnWave *best;
            SquadTask *prev;
            SquadTask *next;
            s32 done;

                        if (item != 0) {
            item->x = vu0_load_f(&obj->position_x);
            item->y = vu0_load_f(&obj->position_y);
            best = 0;
            done = 0;
            for (zone = owner->first_wave; zone != 0 && !done; zone = zone->next_wave) {
                if (__builtin_fabsf(zone->x - item->x) < 1.0f && item->y < zone->y) {
                    best = zone;
                    done = 1;
                }
            }
            prev = 0;
            next = best != 0 ? best->first_task : owner->first_task;
            done = 0;
            while (!done) {
                if (next != 0 && item->y < next->y) {
                    prev = next;
                    next = next->next_task;
                } else {
                    done = 1;
                }
            }
            if (prev != 0) {
                prev->next_task = item;
            } else if (best != 0) {
                best->first_task = item;
            } else {
                owner->first_task = item;
            }
            item->next_task = next;
            item->assigned_member = 0;
            item->score = 0;
            item->encounter = owner;
            item->serial = ++encounter_task_next_serial.n;
            }
        }
        obj = obj->next_moby;
    } while (obj != 0);
}
