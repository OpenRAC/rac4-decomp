/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern u64 D_00247760[];
extern s32 vram_layout[];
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
        s32 f38;
        s32 f3C;
    } w;
} GsPacket;
typedef struct {
    s32 data_offset;
    s32 f4;
} ShrubClassMesh;
typedef struct {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[2];
    s16 f16;
    s32 f18;
    s32 f1C;
    u8 pad20[6];
    u16 f26;
    s16 f28;
    u8 pad2A[2];
    s32 f2C;
    u8 pad30[0x10];
    ShrubClassMesh list[1];
} Class;
typedef struct {
    s32 n;
} Count;
extern Count shrub_class_count;
extern u8 *shrub_classes[];
extern s16 shrub_class_ids[];
extern s32 D_0032A2E0[];
extern s32 shrub_class_find_index_level(s16);
extern u8 shrub_class_texture_indices[];

static __inline__ s32 at_least_1(s32 x) {
    return x > 0 ? x : 1;
}

/* Registers a shrub class: adds it to the class tables, relocates its data, sets up the
   billboard registers when given, stores texture indices and fills the texture registers of its
   packets. */
void shrub_class_register(Class *shrub_class, TextureEntry *textures, Quad *texture_indices, s16 *billboard, s32 class_id) {
    s32 i;
    s32 j;
    u8 *indices;
    GsPacket *billboard_packet;

    shrub_class_ids[shrub_class_count.n] = class_id;
    shrub_classes[shrub_class_count.n] = (u8 *)shrub_class;
    shrub_class->f26 = shrub_class_count.n;
    D_0032A2E0[shrub_class_count.n] = shrub_class->f10 * 1024.0f;
    shrub_class_count.n++;
    shrub_class->f18 = 0;
    shrub_class->f16 = 0;
    if (shrub_class->f2C != 0) {
        shrub_class->f2C += (s32)shrub_class;
    }
    {
        s32 n;

        for (n = 0; n < shrub_class->f28; n++) {
            shrub_class->list[n].data_offset += (s32)shrub_class;
        }
    }
    if (shrub_class->f1C != 0) {
        s32 k10;
        s32 k14;

        shrub_class->f1C += (s32)shrub_class;
        billboard_packet = (GsPacket *)shrub_class->f1C;
        k10 = billboard_packet->w.f10;
        k14 = billboard_packet->w.f14;
        if (billboard != 0) {
            s32 buf[4];
            s32 b;

            for (b = 0; b < 4; b++) {
                s32 width = billboard[0] >> (b + 6);
                buf[b] = at_least_1(width);
            }
            {
                s32 base = vram_layout[11] >> 8;
                s32 tw = 30 - plzcw_asm(billboard[0]);
                s32 th = 30 - plzcw_asm(billboard[1]);
                s32 mxl = billboard[2] - 1;
                s32 cbp = billboard[3] + base;
                s32 tbp0 = billboard[4] + base;
                s32 tbp1 = billboard[5] + base;
                s32 tbp2 = billboard[6] + base;
                s32 tbp3 = billboard[7] + base;

                billboard_packet->q.d10 = ((u64)mxl << 2) | ((u64)1 << 5) | ((u64)k14 << 6) |
                           ((u64)k10 << 32);
                billboard_packet->q.d20 = ((u64)tbp0 << 0) | ((u64)buf[0] << 14) | ((u64)0x13 << 20) |
                           ((u64)tw << 26) | ((u64)th << 30) | ((u64)1 << 34) |
                           ((u64)cbp << 37) | ((u64)4 << 61);
                billboard_packet->q.d30 = ((u64)tbp1 << 0) | ((u64)buf[1] << 14) | ((u64)tbp2 << 20) |
                           ((u64)buf[2] << 34) | ((u64)tbp3 << 40) | ((u64)buf[3] << 54);
            }
        } else {
            s32 d;

            for (d = 0; D_00247760[(d + 1) * 3] != 0; d++) {
            }
            {
                u64 v0 = D_00247760[d * 3];
                u64 v1 = D_00247760[d * 3 + 1];
                u64 v2 = D_00247760[d * 3 + 2];
                billboard_packet->q.d20 = v0;
                billboard_packet->q.d30 = v2;
                billboard_packet->q.d10 = (v1 & 0x1C) | ((u64)1 << 5) | ((u64)k14 << 6) | ((u64)k10 << 32);
            }
        }
    }

    indices = shrub_class_texture_indices + (shrub_class_find_index_level(class_id) << 4);
    *(Quad *)indices = *texture_indices;

    for (i = 0; i < shrub_class->f28; i++) {
        u8 *sub = (u8 *)shrub_class->list[i].data_offset;
        s32 *g = (s32 *)(sub + 0x10);
        GsPacket *pkt = (GsPacket *)((u8 *)g + (g[1] << 4) + 0x10);

        for (j = 0; j < g[0]; j++) {
            s32 t = indices[pkt->w.f20];
            s32 k0 = pkt->w.f0;
            s32 k4 = pkt->w.f4;
            s32 k10 = pkt->w.f10;
            s32 k14 = pkt->w.f14;

            if (textures != 0) {
                TextureEntry *e = &textures[t];
                s32 base = vram_layout[11] >> 8;
                s32 w = (s16)e->w;
                s32 tbw = at_least_1(w >> 6);
                s32 tbw1 = at_least_1(w >> 7);
                s32 tw, th, cbp, mxl, tbp2, tbp3;
                tw = 30 - plzcw_asm(w);
                th = 30 - plzcw_asm(e->h);
                cbp = e->cbp + base;
                mxl = e->nmip - 1;
                tbp2 = e->tbp2 + base;
                tbp3 = e->tbp3 + base;

                pkt->q.d0 = ((u64)mxl << 2) | ((u64)1 << 5) | ((u64)k4 << 6) |
                            ((u64)k0 << 32);
                pkt->q.d10 = ((u64)k10 << 0) | ((u64)k14 << 2) | ((u64)t << 24);
                pkt->q.d20 = ((u64)tbw1 << 14) | ((u64)tbp2 << 20) | ((u64)1 << 34) |
                             ((u64)tbp3 << 40) | ((u64)1 << 54);
                pkt->q.d30 = ((u64)tbw << 14) | ((u64)0x13 << 20) | ((u64)tw << 26) |
                             ((u64)th << 30) | ((u64)1 << 34) | ((u64)cbp << 37) |
                             ((u64)4 << 61);
            } else {
                u64 v0 = D_00247760[t * 3];
                u64 v1 = D_00247760[t * 3 + 1];
                u64 v2 = D_00247760[t * 3 + 2];
                pkt->q.d0 = (v1 & 0x1C) | ((u64)1 << 5) | ((u64)k4 << 6) | ((u64)k0 << 32);
                pkt->q.d10 = ((u64)k10 << 0) | ((u64)k14 << 2) | ((u64)t << 24);
                pkt->q.d20 = v2;
                pkt->q.d30 = v0;
            }
            pkt++;
        }
    }
}
