/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    u16 w;
    s16 h;
    s16 nmip;
    s16 cbp;
    s16 tbp2;
    s16 tbp3;
} TextureEntry;

typedef union {
    struct {
        u64 d0;
        u64 r8;
        u64 d10;
        u64 r18;
        u64 d20;
        u64 r28;
        u64 d30;
        u64 r38;
        u64 d40;
        u64 r48;
    } q;
    struct {
        s32 f0;
        s32 f4;
        s32 f8;
        s32 fC;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1C;
        s32 f20;
        s32 f24;
        s32 f28;
        s32 f2C;
        s32 f30;
        s32 f34;
        s32 f38[6];
    } w;
} GsPacket;

typedef struct {
    s32 data_offset;
    s32 pad4[3];
} ClassPart;

typedef struct {
    s32 f[3];
    u8 b[4];
    f32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
    s32 f30;
    s32 f34;
    u8 pad38[6];
    s16 f3E;
    u8 pad40[6];
    s16 f46;
    f32 f48;
} Class;

typedef struct {
    s32 n;
} Count;

extern Count tie_class_count;
extern u8 *tie_classes[];
extern s16 tie_class_ids[];
extern s32 D_00331700[];
extern u8 tie_class_texture_indices[];
extern u64 D_00247760[];
extern s32 vram_layout[];
extern s32 tie_class_find_index_level(s16);

/* x, but never less than 1. */
static __inline__ s32 at_least_1(s32 x) {
    return x > 0 ? x : 1;
}

/* Registers a tie class: adds it to the class tables, turns the offsets in its data into
   addresses, stores its texture indices and fills the texture registers of its packets from the
   level textures or, without them, the class texture table. */
/* Registers a tie class: puts it into the class tables, turns the offsets in its data into addresses,
 * stores its texture indices and sets the texture registers of its packets, from the level's textures or,
 * without them, from the class texture table. */
void tie_class_register(Class *tie_class, TextureEntry *textures, Quad *texture_indices, s32 class_id) {
    s32 i;
    s32 j;
    s32 k;
    u8 *indices;
    GsPacket *packet;

    tie_class_ids[tie_class_count.n] = class_id;
    tie_classes[tie_class_count.n] = (u8 *)tie_class;
    tie_class->f46 = tie_class_count.n;
    D_00331700[tie_class_count.n] = tie_class->f48 * 1024.0f;
    tie_class_count.n++;
    tie_class->f20 = -1;
    tie_class->f3E = 0;

    for (i = 0; i < 3; i++) {
        if (tie_class->f[i] != 0) {
            tie_class->f[i] += (s32)tie_class;
            for (j = 0; j < tie_class->b[i]; j++) {
                ((ClassPart *)tie_class->f[i])[j].data_offset += tie_class->f[i];
            }
        }
    }
    if (tie_class->b[1] == 0) {
        tie_class->f10 = 8188.0f;
        tie_class->f14 = 8190.0f;
    }
    if (tie_class->b[2] == 0) {
        tie_class->f18 = 8192.0f;
    }
    tie_class->f30 = 0;
    tie_class->f34 += (s32)tie_class;
    tie_class->f1C += (s32)tie_class;

    indices = tie_class_texture_indices + (tie_class_find_index_level(class_id) << 4);
    *(Quad *)indices = *texture_indices;

    packet = (GsPacket *)tie_class->f1C;
    for (k = 0; k < tie_class->b[3]; k++) {
        s32 texture_index = indices[k];
        s32 k10 = packet->w.f10;
        s32 k14 = packet->w.f14;
        s32 k30 = packet->w.f30;
        s32 k34 = packet->w.f34;

        if (textures != 0) {
            TextureEntry *e = &textures[texture_index];
            s32 base = vram_layout[11] >> 8;
            s32 w = (s16)e->w;
            s32 tbw = w >> 6 < 1 ? 1 : w >> 6;
            s32 tbw1 = at_least_1(w >> 7);
            s32 tw, th, cbp, mxl, tbp2, tbp3;
            tw = 30 - plzcw_asm(w);
            th = 30 - plzcw_asm(e->h);
            cbp = e->cbp + base;
            mxl = e->nmip - 1;
            tbp2 = e->tbp2 + base;
            tbp3 = e->tbp3 + base;

            packet->q.d0 = ((u64)tbw << 14) | ((u64)0x13 << 20) | ((u64)tw << 26) |
                           ((u64)th << 30) | ((u64)1 << 34) | ((u64)cbp << 37) |
                           ((u64)4 << 61);
            packet->q.d10 = ((u64)mxl << 2) | ((u64)1 << 5) | ((u64)k14 << 6) |
                            ((u64)k10 << 32);
            packet->q.d20 = ((u64)tbw1 << 14) | ((u64)tbp2 << 20) | ((u64)1 << 34) |
                            ((u64)tbp3 << 40) | ((u64)1 << 54);
            packet->q.d30 = ((u64)k30 << 0) | ((u64)k34 << 2) | ((u64)texture_index << 24);
        } else {
            u64 v0 = D_00247760[texture_index * 3];
            u64 v1 = D_00247760[texture_index * 3 + 1];
            u64 v2 = D_00247760[texture_index * 3 + 2];
            packet->q.d0 = v0;
            packet->q.d10 = (v1 & 0x1C) | ((u64)1 << 5) | ((u64)k14 << 6) | ((u64)k10 << 32);
            packet->q.d20 = v2;
            packet->q.d30 = ((u64)k30 << 0) | ((u64)k34 << 2) | ((u64)texture_index << 24);
        }
        packet++;
    }
}
