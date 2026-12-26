#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s16 kind;
    u8 count;
    u8 first;
    s32 id;
    u8 pad8[0x10];
    s32 f18;
    u8 pad1C[8];
} WaveSpawnSlot;

typedef struct SpawnWave {
    u8 pad0[0x50];
    WaveSpawnSlot parts[8];
    s32 f170;
    s32 used;
    s32 f178;
    u8 f17C;
    u8 pad17D;
    s16 f17E;
    u8 pad180[0x18];
    f32 start_delay_seconds;
    s32 delay_frames;
    u8 pad1A0[2];
    s16 f1A2;
    u8 pad1A4[4];
    s32 first_task;
    struct SpawnWave *next;
    void *owner;
    u8 pad1B4[4];
    s32 serial;
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C8[0x12];
    u8 cleared_switch_set;
    u8 f1DB;
    u8 f1DC;
} SpawnWave;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[4];
    Class *cls;
    struct Moby *next;
    u8 pad2C[0x44];
    f32 scale;
    u8 pad74[0x38];
    SpawnWave *emitter;
    u8 padB0[0xC];
    s16 oClass;
} Moby;

typedef struct {
    u8 pad0[0x3F0];
    SpawnWave *list;
    f32 *volume;
} Camera;

extern Moby *moby_active_list_head;
struct { u16 n; } encounter_wave_next_serial = { 0 };

extern s32 cuboid_contains_point(f32 *, f32 *, s32);

/* Gathers the emitters that are inside the camera's volume into a list sorted by distance and resets their parts. */
void encounter_collect_waves(Camera *camera) {
    Moby *m;
    SpawnWave *e;
    SpawnWave *prev;
    SpawnWave *cur;
    s32 done;
    s32 count;
    s32 i;
    s32 k;

    if (camera == 0)
        return;
    *(s32 *)&camera->list = 0;
    for (m = moby_active_list_head; m != 0; m = m->next) {
        if (m->oClass == 0x2112 && cuboid_contains_point(m->pos, camera->volume, 0) && m->emitter != 0) {
            e = m->emitter;
            e->x = vu0_load_f(&m->pos[0]);
            e->y = vu0_load_f(&m->pos[1]);
            prev = 0;
            done = 0;
            e->z = m->scale / m->cls->scale * 3.0f - 2.0f;
            cur = camera->list;
            do {
                if (cur != 0 && e->x <= cur->x) {
                    prev = cur;
                    cur = cur->next;
                } else {
                    done = 1;
                }
            } while (!done);
            if (prev != 0)
                prev->next = e;
            else
                camera->list = e;
            count = 0;
            e->delay_frames = (s32)(e->start_delay_seconds * 60.0f);
            e->next = cur;
            e->used = 0;
            e->f178 = 0;
            e->f1DC = e->f170 == -1;
            e->f17C = 0;
            e->f17E = 0;
            e->cleared_switch_set = 0;
            e->f1DB = 0;
            e->first_task = 0;
            e->f1A2 = 0;
            for (i = 0; i < 8; i++) {
                if (e->parts[i].id != -1) {
                    e->parts[i].first = count++;
                    e->used |= 1 << e->parts[i].first;
                } else if (e->parts[i].kind != -1) {
                    e->parts[i].first = count;
                    count += e->parts[i].count;
                    for (k = 0; k < e->parts[i].count; k++)
                        e->used |= 1 << (e->parts[i].first + k);
                }
                e->parts[i].f18 = 0;
            }
            e->owner = camera;
            e->serial = ++encounter_wave_next_serial.n;
        }
    }
}
