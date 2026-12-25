#include "common.h"
#include "vu0.h"

typedef struct {
    s16 kind;
    u8 count;
    u8 first;
    s32 id;
    u8 pad8[0x10];
    s32 f18;
    u8 pad1C[8];
} Part;

typedef struct Emitter {
    u8 pad0[0x50];
    Part parts[8];
    s32 f170;
    s32 used;
    s32 f178;
    u8 f17C;
    u8 pad17D;
    s16 f17E;
    u8 pad180[0x18];
    f32 f198;
    s32 f19C;
    u8 pad1A0[2];
    s16 f1A2;
    u8 pad1A4[4];
    s32 f1A8;
    struct Emitter *next;
    void *owner;
    u8 pad1B4[4];
    s32 serial;
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C8[0x12];
    u8 f1DA;
    u8 f1DB;
    u8 f1DC;
} Emitter;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[4];
    Class *cls;
    struct Moby *next;
    u8 pad2C[0x44];
    f32 f70;
    u8 pad74[0x38];
    Emitter *emitter;
    u8 padB0[0xC];
    s16 oClass;
} Moby;

typedef struct {
    u8 pad0[0x3F0];
    Emitter *list;
    f32 *volume;
} Camera;

extern Moby *D_00222D34;
struct { u16 n; } D_0021E92C = { 0 };

extern s32 func_00472518(f32 *, f32 *, s32);

/* Gathers the emitters that are inside the camera's volume into a list sorted by distance and resets their parts. */
void func_L01_0056B370(Camera *camera) {
    Moby *m;
    Emitter *e;
    Emitter *prev;
    Emitter *cur;
    s32 done;
    s32 count;
    s32 i;
    s32 k;

    if (camera == 0)
        return;
    *(s32 *)&camera->list = 0;
    for (m = D_00222D34; m != 0; m = m->next) {
        if (m->oClass == 0x2112 && func_00472518(m->pos, camera->volume, 0) && m->emitter != 0) {
            e = m->emitter;
            e->x = vu0_load_f(&m->pos[0]);
            e->y = vu0_load_f(&m->pos[1]);
            prev = 0;
            done = 0;
            e->z = m->f70 / m->cls->f24 * 3.0f - 2.0f;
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
            e->f19C = (s32)(e->f198 * 60.0f);
            e->next = cur;
            e->used = 0;
            e->f178 = 0;
            e->f1DC = e->f170 == -1;
            e->f17C = 0;
            e->f17E = 0;
            e->f1DA = 0;
            e->f1DB = 0;
            e->f1A8 = 0;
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
            e->serial = ++D_0021E92C.n;
        }
    }
}
