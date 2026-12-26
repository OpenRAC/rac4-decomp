/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf31 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
    s32 i[4];
} Vec4;

typedef struct {
    Vec4 r[4];
} Mtx;

typedef struct {
    /* 0x00 */ Vec4 bounds;
    /* 0x10 */ u16 occlusion;
    /* 0x12 */ s16 index;
    /* 0x14 */ u16 h14;
    /* 0x16 */ u16 h16;
    /* 0x18 */ u16 h18;
    /* 0x1A */ u16 h1A;
    /* 0x1C */ u8 draw_distance;
    /* 0x1D */ u8 class_index;
    /* 0x1E */ u8 b1E;
    /* 0x1F */ u8 b1F;
} Tie;

typedef struct {
    u8 pad0[0x20];
    s32 first_instance;
    u8 pad24[0x30 - 0x24];
    char *mark;
    u8 pad34[0x38 - 0x34];
    s16 h38;
    u8 pad3A[4];
    u16 instance_count;
    f32 f40;
    u8 pad44[0xC];
    Vec4 sphere;
} TieClass;

typedef struct {
    /* 0x00 */ Vec4 bounds;
    /* 0x10 */ f32 draw_distance;
    u8 pad14[3];
    /* 0x17 */ u8 b17;
    /* 0x18 */ s16 index;
    /* 0x1A */ u8 class_index;
    /* 0x1B */ u8 b1B;
    /* 0x1C */ u16 h1C;
    /* 0x1E */ u16 h1E;
} Shrub;

typedef struct {
    /* 0x00 */ Vec4 sphere;
    /* 0x10 */ u8 pad10[6];
    /* 0x16 */ u16 instance_count;
    /* 0x18 */ Shrub *first_instance;
    /* 0x1C */ f32 *p1C;
    /* 0x20 */ f32 f20;
} ShrubClass;

typedef struct {
    u8 pad0[0x36];
    u16 h36;
    u8 pad38[2];
    u16 h3A;
    u8 pad3C;
    u8 b3D;
    u8 pad3E[2];
} Tfrag;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} OnlineSessionState;

typedef struct {
    u8 pad0[0x14];
    u16 *f14;
    s32 f18;
    s32 f1C;
} ChunkState;

typedef struct {
    u8 pad0[0x14];
    s32 tie_cache;
    u8 pad18[0x84 - 0x18];
    char *f84;
    char *f88;
} LevelAssetPointers;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} CollisionHit;

extern OnlineSessionState online_session_state;
extern LevelAssetPointers level_asset_pointers;
extern CollisionHit collision_hit;
extern ChunkState chunk_state;
extern s32 shrub_light_colors_upload_tag[];
extern u8 D_00100AE0[];
extern u8 coll_object_grid[];
extern u8 D_00269CE0[];
extern u8 point_lights[];
extern u8 point_light_state[];
extern u8 level_directional_lights[];
extern u8 D_0032C700[];
extern TieClass *tie_classes[];
extern ShrubClass *shrub_classes[];

extern s32 tfrag_count;
extern Tfrag *tfrags;
extern s32 tie_count;
extern Tie *tie_instances;
extern Tie *tie_instances_end;
extern Mtx *tie_matrices;
extern s32 tie_cache_memory;
extern s32 tie_cache_head;
extern s32 tie_cache_tail;
extern s32 tie_cache_used_size;
extern u8 *tie_cache_descriptors;
extern s32 tie_color_cache_size;
extern Tie *split_view_tie_instances[];
extern Tie *view_tie_instances_ends[];
extern char *split_screen_third_view_heap_block[];
extern char *split_screen_fourth_view_heap_block[];
extern s32 view_tie_color_heads[];
extern s32 view_tie_color_tails[];
extern s32 view_tie_color_sizes[];
extern char *view_tie_color_slot_lists[];
extern s32 shrub_count;
extern Shrub *shrub_instances;
extern Shrub *shrub_instances_end;
extern Mtx *shrub_matrices;
extern u8 *shrub_light_colors;
extern char **D_0021E714;
extern s32 D_0021E718;
extern char **D_0021E71C;
extern s32 D_0021E720;
extern s32 occlusion_enabled;
extern s32 occlusion_mode;
extern u16 *moby_occlusion_pairs;
s32 moby_occlusion_pair_count = 0;

extern void vif0_send_chain_once(const void *);
extern void mem_clear_quadword_pairs(void *, s32);
extern void copy_aligned(void *, const void *, s32);
extern void fill_words(void *, s32, s32);
extern void mem_copy_quadword_pairs(void *, const void *, s32);
extern void func_004FE4A0(void);
extern void tfrag_apply_lighting(void *);
extern void func_004FE4D8(void);
extern s32 tie_class_find_index_level(s16 a0);
extern u32 shrub_class_find_index_level(s32 arg0);
extern void shrub_instances_compute_light_colors(void *);

static __inline__ f32 vec_len(vu0_q v) {
    vu0_q saved[2];
    f32 x;
    vu0_q root = vu0_sqrt(vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]), saved);
    x = vu0_read_x(root);
    return x;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a >= b ? a : b;
}

static __inline__ void set_inverse_length(f32 *v, vu0_q row) {
    v[3] = 1.0f / vec_len(row);
}

static __inline__ void set_w_bits(s32 *v, s32 bits) {
    v[3] = bits;
}

// Unpacks the level's instanced ties and shrubs, their tables and occlusion data into the heap.
char *level_load_scenery(char *data, s32 unused, char *heap) {
    vif0_send_chain_once(D_00100AE0);
    collision_hit.f10 = 0;
    collision_hit.f14 = 0;
    mem_clear_quadword_pairs(coll_object_grid, 0x1C000);
    mem_clear_quadword_pairs(D_00269CE0, 0xC0);
    mem_clear_quadword_pairs(point_lights, 0x100);
    mem_clear_quadword_pairs(point_light_state, 0x180);
    mem_clear_quadword_pairs(level_directional_lights, 0x400);
    {
        char *s = data + *(s32 *)data;
        s32 n = *(s32 *)s;

        s += 0x10;
        if (!(n < 0xC))
            n = 0xC;
        if (n)
            copy_aligned(level_directional_lights, s, n << 6);
    }
    {
        s32 i;

        for (i = 0; i < tfrag_count; i++)
            *(u16 *)&tfrags[i].h36 = 0xFFFF;
    }
    {
        s32 i = 0;

        while (i < tfrag_count) {
            u16 *q = (u16 *)0x70003000;
            s32 k = 0;

            while (k < 0x3FF && i < tfrag_count) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            func_004FE4A0();
            tfrag_apply_lighting((void *)0x70003000);
            func_004FE4D8();
        }
    }
    level_asset_pointers.f84 = heap;

    /* the ties */
    {
        char *s = data + *(s32 *)(data + 8);
        s32 n = *(s32 *)s;
        char *mark;
        s32 last;
        s32 i;

        s += 0x10;
        tie_count = n;
        if (n >= 0x1000)
            tie_count = 0xFFF;
        tie_instances = (Tie *)heap;
        tie_cache_memory = level_asset_pointers.tie_cache;
        heap += tie_count << 5;
        tie_color_cache_size = 0x10000;
        tie_cache_descriptors = D_0032C700;
        tie_cache_head = 0;
        tie_cache_tail = 0;
        tie_cache_used_size = 0;
        if (tie_count)
            fill_words(tie_instances, 0, tie_count << 5);
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        tie_matrices = (Mtx *)heap;
        heap += tie_count << 6;
        if (tie_count)
            fill_words(tie_matrices, 0, tie_count << 6);
        mark = heap;
        last = -1;
        tie_instances_end = tie_instances + tie_count;
        for (i = 0; i < tie_count; i++) {
            Tie *tie = tie_instances + i;
            Mtx *m = tie_matrices + i;
            s32 draw;
            s32 occl;
            f32 scale;

            tie->class_index = tie_class_find_index_level(*(s16 *)s);
            if (tie->class_index != last) {
                tie_classes[tie->class_index]->first_instance = i;
                tie_classes[tie->class_index]->instance_count = 0;
                tie_classes[tie->class_index]->mark = mark;
                last = tie->class_index;
            }
            tie_classes[tie->class_index]->instance_count++;
            draw = *(s32 *)(s + 4) >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((tie_classes[tie->class_index]->h38 + 3) >> 1) << 2;
            tie->draw_distance = draw;
            tie->h18 = 0;
            tie->h1A = 0xFFFF;
            tie->h16 = 0;
            tie->h14 = 0xFFFF;
            tie->b1F = 0xFF;
            occl = *(s32 *)(s + 0xC);
            m->r[0].q = *(vu0_q *)(s + 0x10);
            m->r[1].q = *(vu0_q *)(s + 0x20);
            m->r[2].q = *(vu0_q *)(s + 0x30);
            m->r[3].q = *(vu0_q *)(s + 0x40);
            s += 0x50;
            if (m->r[0].f[0] * (m->r[1].f[1] * m->r[2].f[2] - m->r[1].f[2] * m->r[2].f[1])
                + m->r[1].f[0] * (m->r[0].f[2] * m->r[2].f[1] - m->r[0].f[1] * m->r[2].f[2])
                + m->r[2].f[0] * (m->r[0].f[1] * m->r[1].f[2] - m->r[0].f[2] * m->r[1].f[1]) < 0.0f)
                tie->b1E |= 8;
            tie->occlusion = occl;
            tie->index = i;
            m->r[3].f[3] = tie_classes[tie->class_index]->f40;
            *(vu0_q *)tie = vu0_turn(tie_classes[tie->class_index]->sphere.q, &m->r[0].q);
            scale = vec_len(m->r[0].q);
            scale = larger(scale, vec_len(m->r[1].q));
            scale = larger(scale, vec_len(m->r[2].q));
            tie->bounds.f[3] = tie_classes[tie->class_index]->sphere.f[3] * scale;
            *(vu0_q *)tie = vu0_scale(tie->bounds.q, vu0_load_x(m->r[3].f[3]));
            *(vu0_q *)tie = vu0_add_xyz(tie->bounds.q, m->r[3].q);
            set_inverse_length((tie_matrices + i)->r[0].f, (tie_matrices + i)->r[0].q);
            set_inverse_length((tie_matrices + i)->r[1].f, (tie_matrices + i)->r[1].q);
            set_inverse_length((tie_matrices + i)->r[2].f, (tie_matrices + i)->r[2].q);
            *(u16 *)&tie->h18 = *(u16 *)s;
            s += 0x10;
        }
        fill_words(heap, 0, mark - heap);
        heap = (char *)(((s32)mark + 0x3F) & 0xFFFFFFC0u);
    }

    /* tie groups */
    if (*(s32 *)(data + 0x20)) {
        s16 *s = (s16 *)(data + *(s32 *)(data + 0x20));
        s32 id = *s++;

        while (id != -1) {
            if (id < tie_count) {
                Tie *tie = tie_instances + id;
                TieClass *cls = tie_classes[tie->class_index];
                s32 n = *s;
                s32 w = cls->h38 + 3;
                char *dst = cls->mark + (((w >> 1) * (id - cls->first_instance)) << 2);

                if (n == (w & 0xFFFE))
                    copy_aligned(dst, s + 1, n << 1);
            }
            s += *s + 1;
            id = *s++;
        }
    }

    /* a relocated pointer table */
    {
        s32 *s = (s32 *)(data + *(s32 *)(data + 0xC));
        s32 n = *s++;
        s32 size = *s++;
        s32 *offs;
        char *base;

        s += 2;
        offs = s;
        D_0021E714 = (char **)heap;
        heap += n << 2;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        s += (n + 3) & ~3;
        base = heap;
        heap += size;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        if (n) {
            s32 i;

            for (i = 0; i < n; i++) {
                if (offs[i] != -1) {
                    D_0021E718 = i + 1;
                    D_0021E714[i] = base + offs[i];
                } else {
                    D_0021E714[i] = 0;
                }
            }
        }
        if (size)
            mem_copy_quadword_pairs(base, (char *)(((s32)s + 0xF) & ~0xF), size);
    }
    if (online_session_state.f14 >= 2) {
        s32 i;

        if (online_session_state.f14 >= 3) {
            split_screen_third_view_heap_block[0] = heap;
            heap += 0x80000;
        }
        if (online_session_state.f14 == 4) {
            split_screen_fourth_view_heap_block[0] = heap;
            heap += 0x80000;
        }
        for (i = 0; i < online_session_state.f14; i++) {
            if (i == 0) {
                split_view_tie_instances[0] = tie_instances;
                view_tie_instances_ends[0] = tie_instances_end;
                view_tie_color_slot_lists[0] = (char *)tie_cache_descriptors;
            } else {
                split_view_tie_instances[i] = (Tie *)heap;
                heap += tie_count << 5;
                heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
                if (tie_count)
                    copy_aligned(split_view_tie_instances[i], tie_instances, tie_count << 5);
                view_tie_instances_ends[i] = split_view_tie_instances[i] + tie_count;
                view_tie_color_slot_lists[i] = heap;
                heap += 0x2000;
            }
            view_tie_color_heads[i] = tie_cache_head;
            view_tie_color_tails[i] = tie_cache_tail;
            view_tie_color_sizes[i] = tie_cache_used_size;
        }
    }
    level_asset_pointers.f88 = heap;

    /* the shrubs */
    {
        char *s = data + *(s32 *)(data + 0x14);
        s32 n = *(s32 *)s;
        s32 last;
        s32 i;
        s32 j;

        shrub_instances = (Shrub *)heap;
        s += 0x10;
        shrub_count = n;
        heap += n << 5;
        if (n)
            fill_words(shrub_instances, 0, n << 5);
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        shrub_matrices = (Mtx *)heap;
        heap += shrub_count << 6;
        if (shrub_count)
            fill_words(shrub_matrices, 0, shrub_count << 6);
        shrub_light_colors = (u8 *)heap;
        heap += shrub_count * 0x60;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        if (shrub_count)
            fill_words(shrub_light_colors, 0, shrub_count * 0x60);
        last = -1;
        shrub_light_colors_upload_tag[1] = (s32)shrub_light_colors;
        shrub_instances_end = shrub_instances + shrub_count;
        for (i = 0; i < shrub_count; i++) {
            Shrub *shrub = shrub_instances + i;
            Mtx *m = shrub_matrices + i;
            s32 cls;
            f32 a, b, scale, t, f;
            s32 w, h, r, g, bl;

            cls = shrub_class_find_index_level(*(s16 *)s);
            shrub->class_index = cls;
            if (cls != last) {
                last = cls;
                shrub_classes[cls]->first_instance = shrub;
                shrub_classes[cls]->instance_count = 0;
            }
            shrub_classes[cls]->instance_count++;
            shrub->index = i;
            f = *(f32 *)(s + 4);
            shrub->h1E = 0xFFFF;
            t = larger(f, 16.0f);
            shrub->b1B = 0;
            shrub->draw_distance = t;
            if (shrub_classes[cls]->p1C) {
                shrub->b17 = *shrub_classes[cls]->p1C;
                shrub->draw_distance = larger(t, shrub->b17 + 24.0f);
            }
            m->r[0].q = *(vu0_q *)(s + 0x10);
            m->r[1].q = *(vu0_q *)(s + 0x20);
            m->r[2].q = *(vu0_q *)(s + 0x30);
            m->r[3].q = *(vu0_q *)(s + 0x40);
            m->r[3].f[3] = shrub_classes[cls]->f20;
            set_w_bits(m->r[2].i, 0);
            s += 0x50;
            if (shrub_classes[cls]->p1C && !((s32 *)shrub_classes[cls]->p1C)[7]) {
                a = (vec_len(m->r[0].q) + vec_len(m->r[1].q)) * 0.5f;
                b = vec_len(m->r[2].q);
                h = a * 4096.0f;
                w = b * 4096.0f;
                if (h > 0x10000)
                    h = 0x10000;
                if (w > 0x10000)
                    w = 0x10000;
                set_w_bits(m->r[2].i, h | (w << 16));
            }
            r = *(s32 *)s;
            s += 4;
            g = *(s32 *)s;
            s += 4;
            bl = *(s32 *)s;
            s += 8;
            g = (g << 8) | 0x80000000;
            m->r[0].i[3] = (bl << 16) | g | r;
            shrub->h1C = *(u16 *)s;
            s += 0x10;
            *(vu0_q *)shrub = vu0_turn(shrub_classes[cls]->sphere.q, &m->r[0].q);
            scale = vec_len(m->r[0].q);
            scale = larger(scale, vec_len(m->r[1].q));
            b = vec_len(m->r[2].q);
            scale = larger(scale, b);
            shrub->bounds.f[3] = shrub_classes[cls]->sphere.f[3] * scale;
            *(vu0_q *)shrub = vu0_scale(shrub->bounds.q, vu0_load_x(m->r[3].f[3]));
            *(vu0_q *)shrub = vu0_add_xyz(shrub->bounds.q, m->r[3].q);
        }
        j = 0;
        while (j < shrub_count) {
            u16 *q = (u16 *)0x70000000;
            s32 k = 0;

            while (j < shrub_count && k < 0xFA0) {
                *q++ = j;
                k++;
                j++;
            }
            *q = 0xFFFF;
            func_004FE4A0();
            shrub_instances_compute_light_colors((void *)0x70000000);
            func_004FE4D8();
        }
        {
            s32 c;

            for (c = 0; c < shrub_count; c++) {
                u8 *q = shrub_light_colors + c * 0x60;
                s32 r = 0;
                s32 g = 0;
                s32 b = 0;
                s32 texels = 24;
                s32 k;

                for (k = 0; k < texels; k++) {
                    r += q[0];
                    g += q[1];
                    b += q[2];
                    q += 4;
                }
                g /= texels;
                b /= texels;
                r /= texels;
                *(s32 *)&shrub_matrices[c].r[1].i[3] = (b << 16) | (g << 8) | r;
            }
        }
    }

    /* a second relocated pointer table */
    {
        s32 *s = (s32 *)(data + *(s32 *)(data + 0x18));
        s32 n = *s++;
        s32 size = *s++;
        s32 *offs;
        char *base;

        s += 2;
        offs = s;
        D_0021E71C = (char **)heap;
        heap += n << 2;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        s += n;
        base = heap;
        heap += size;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        if (n) {
            s32 i;

            for (i = 0; i < n; i++) {
                if (offs[i] != -1) {
                    D_0021E720 = i + 1;
                    D_0021E71C[i] = base + offs[i];
                } else {
                    D_0021E71C[i] = 0;
                }
            }
        }
        if (size)
            mem_copy_quadword_pairs(base, (char *)(((s32)s + 0xF) & ~0xF), size);
    }

    /* occlusion */
    if (occlusion_enabled && *(s32 *)(data + 0x1C)) {
        s32 *q = (s32 *)(data + *(s32 *)(data + 0x1C));
        s32 *q0 = q;
        s32 n1 = q[0];
        s32 n2 = q[1];
        s32 n3 = q[2];
        s32 bad1 = 1;
        s32 bad2;

        q += 4;
        if (tfrag_count != chunk_state.f18) {
            if (chunk_state.f18 == n1)
                bad1 = 0;
            chunk_state.f1C = bad1 == 0;
            q += n1 * 2;
        } else if (tfrag_count == n1) {
            s32 i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (tfrags[i].b3D != q[1])
                    bad1 = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        bad2 = 1;
        if (tie_instances_end - tie_instances == n2) {
            s32 i;

            bad2 = 0;
            for (i = 0; i < n2; i++) {
                u16 id = q[1];

                if (tie_instances[i].occlusion != id)
                    bad2 = 1;
                q += 2;
            }
        } else {
            q += n2 * 2;
        }
        moby_occlusion_pairs = (u16 *)heap;
        heap += n3 << 2;
        moby_occlusion_pair_count = n3;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        {
            u16 *p = moby_occlusion_pairs;
            s32 i;

            for (i = 0; i < moby_occlusion_pair_count; i++) {
                *p++ = *(u16 *)q;
                q++;
                *p++ = *(u16 *)q;
                q++;
            }
        }
        if (bad1) {
            s32 i;

            for (i = 0; i < tfrag_count; i++)
                *(u16 *)&tfrags[i].h3A = 0x7F80;
        } else if (tfrag_count != chunk_state.f18) {
            s32 i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                s32 w = q[0];

                chunk_state.f14[i] = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        } else {
            s32 i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                s32 w = q[0];

                *(u16 *)&tfrags[i].h3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            Tie *tie;
            u16 *table;
            s32 i;

            table = (u16 *)(tie_cache_memory + 0xF0000);
            q = q0 + 4 + n1 * 2;
            fill_words(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((u32)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (tie = tie_instances; tie != tie_instances_end; tie++) {
                s32 id = tie->occlusion;

                if ((u32)id < 0x4000) {
                    s16 v = table[id];

                    if (v < 0)
                        *(u16 *)&tie->occlusion = 0x7F80;
                    else
                        *(u16 *)&tie->occlusion = ((v >> 3) << 8) | (1 << (v & 7));
                } else {
                    *(u16 *)&tie->occlusion = 0x7F80;
                }
            }
        } else {
            s32 i;

            q = q0 + 4 + n1 * 2;
            for (i = 0; i < n2; i++) {
                s32 w = q[0];

                *(u16 *)&tie_instances[i].occlusion = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        occlusion_mode = 2;
    } else {
        Tie *tie;
        s32 i;

        for (tie = tie_instances; tie != tie_instances_end; tie++)
            *(u16 *)&tie->occlusion = 0x7F80;
        for (i = 0; i < tfrag_count; i++)
            *(u16 *)&tfrags[i].h3A = 0x7F80;
        occlusion_mode = 0;
        chunk_state.f1C = 0;
    }
    if (online_session_state.f14 >= 2) {
        s32 i;

        for (i = 1; i < online_session_state.f14; i++) {
            s32 j;

            for (j = 0; j < tie_count; j++)
                *(u16 *)&split_view_tie_instances[i][j].occlusion = split_view_tie_instances[0][j].occlusion;
        }
    }
    return heap;
}
