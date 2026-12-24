/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf31 @divpad */
#include "common.h"
#include "vu0.h"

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
    /* 0x10 */ u16 h10;
    /* 0x12 */ s16 h12;
    /* 0x14 */ u16 h14;
    /* 0x16 */ u16 h16;
    /* 0x18 */ u16 h18;
    /* 0x1A */ u16 h1A;
    /* 0x1C */ u8 b1C;
    /* 0x1D */ u8 b1D;
    /* 0x1E */ u8 b1E;
    /* 0x1F */ u8 b1F;
} Tie;

typedef struct {
    u8 pad0[0x20];
    s32 first;
    u8 pad24[0x30 - 0x24];
    char *mark;
    u8 pad34[0x38 - 0x34];
    s16 h38;
    u8 pad3A[4];
    u16 h3E;
    f32 f40;
    u8 pad44[0xC];
    Vec4 sphere;
} TieClass;

typedef struct {
    /* 0x00 */ Vec4 bounds;
    /* 0x10 */ f32 f10;
    u8 pad14[3];
    /* 0x17 */ u8 b17;
    /* 0x18 */ s16 h18;
    /* 0x1A */ u8 b1A;
    /* 0x1B */ u8 b1B;
    /* 0x1C */ u16 h1C;
    /* 0x1E */ u16 h1E;
} Shrub;

typedef struct {
    /* 0x00 */ Vec4 sphere;
    /* 0x10 */ u8 pad10[6];
    /* 0x16 */ u16 h16;
    /* 0x18 */ Shrub *first;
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
} Profile;

typedef struct {
    u8 pad0[0x14];
    u16 *f14;
    s32 f18;
    s32 f1C;
} Type1;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x84 - 0x18];
    char *f84;
    char *f88;
} Slots;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} Coll;

extern Profile D_00172160;
extern Slots D_0023FF00;
extern Coll D_0023EB40;
extern Type1 D_00247700;
extern s32 D_0021FAF0[];
extern u8 D_00100AE0[];
extern u8 D_0024DCE0[];
extern u8 D_00269CE0[];
extern u8 D_00245480[];
extern u8 D_00245580[];
extern u8 D_00245080[];
extern u8 D_0032C700[];
extern TieClass *D_0032C400[];
extern ShrubClass *D_00329960[];

extern s32 D_00222D94;
extern Tfrag *D_00222D90;
extern s32 D_00222DE4;
extern Tie *D_00222DD8;
extern Tie *D_00222DDC;
extern Mtx *D_00222DE0;
extern s32 D_00222DE8;
extern s32 D_00222E04;
extern s32 D_00222E08;
extern s32 D_00222E0C;
extern u8 *D_00222E10;
extern s32 D_00222E14;
extern Tie *D_00222E30[];
extern Tie *D_00222E40[];
extern char *D_00222E58[];
extern char *D_00222E5C[];
extern s32 D_00222E60[];
extern s32 D_00222E70[];
extern s32 D_00222E80[];
extern char *D_00222E90[];
extern s32 D_00222D48;
extern Shrub *D_00222D4C;
extern Shrub *D_00222D50;
extern Mtx *D_00222D54;
extern u8 *D_00222D58;
extern char **D_0021E714;
extern s32 D_0021E718;
extern char **D_0021E71C;
extern s32 D_0021E720;
extern s32 D_002222FC;
extern s32 D_00222308;
extern u16 *D_002223F4;
s32 D_0021E994 = 0;

extern void func_004E7450(const void *);
extern void func_00453630(void *, s32);
extern void func_00453718(void *, const void *, s32);
extern void func_00453608(void *, s32, s32);
extern void func_004537D0(void *, const void *, s32);
extern void func_004FE4A0(void);
extern void func_004E4000(void *);
extern void func_004FE4D8(void);
extern s32 func_L00_00670610(s16 a0);
extern u32 func_L00_00666F80(s32 arg0);
extern void func_L00_00668B80(void *);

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
char *func_L00_005D4570(char *data, s32 unused, char *heap) {
    func_004E7450(D_00100AE0);
    D_0023EB40.f10 = 0;
    D_0023EB40.f14 = 0;
    func_00453630(D_0024DCE0, 0x1C000);
    func_00453630(D_00269CE0, 0xC0);
    func_00453630(D_00245480, 0x100);
    func_00453630(D_00245580, 0x180);
    func_00453630(D_00245080, 0x400);
    {
        char *s = data + *(s32 *)data;
        s32 n = *(s32 *)s;

        s += 0x10;
        if (!(n < 0xC))
            n = 0xC;
        if (n)
            func_00453718(D_00245080, s, n << 6);
    }
    {
        s32 i;

        for (i = 0; i < D_00222D94; i++)
            *(u16 *)&D_00222D90[i].h36 = 0xFFFF;
    }
    {
        s32 i = 0;

        while (i < D_00222D94) {
            u16 *q = (u16 *)0x70003000;
            s32 k = 0;

            while (k < 0x3FF && i < D_00222D94) {
                *q++ = i;
                k++;
                i++;
            }
            *q = 0xFFFF;
            func_004FE4A0();
            func_004E4000((void *)0x70003000);
            func_004FE4D8();
        }
    }
    D_0023FF00.f84 = heap;

    /* the ties */
    {
        char *s = data + *(s32 *)(data + 8);
        s32 n = *(s32 *)s;
        char *mark;
        s32 last;
        s32 i;

        s += 0x10;
        D_00222DE4 = n;
        if (n >= 0x1000)
            D_00222DE4 = 0xFFF;
        D_00222DD8 = (Tie *)heap;
        D_00222DE8 = D_0023FF00.f14;
        heap += D_00222DE4 << 5;
        D_00222E14 = 0x10000;
        D_00222E10 = D_0032C700;
        D_00222E04 = 0;
        D_00222E08 = 0;
        D_00222E0C = 0;
        if (D_00222DE4)
            func_00453608(D_00222DD8, 0, D_00222DE4 << 5);
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        D_00222DE0 = (Mtx *)heap;
        heap += D_00222DE4 << 6;
        if (D_00222DE4)
            func_00453608(D_00222DE0, 0, D_00222DE4 << 6);
        mark = heap;
        last = -1;
        D_00222DDC = D_00222DD8 + D_00222DE4;
        for (i = 0; i < D_00222DE4; i++) {
            Tie *tie = D_00222DD8 + i;
            Mtx *m = D_00222DE0 + i;
            s32 draw;
            s32 occl;
            f32 scale;
            f32 a;

            tie->b1D = func_L00_00670610(*(s16 *)s);
            if (tie->b1D != last) {
                D_0032C400[tie->b1D]->first = i;
                D_0032C400[tie->b1D]->h3E = 0;
                D_0032C400[tie->b1D]->mark = mark;
                last = tie->b1D;
            }
            D_0032C400[tie->b1D]->h3E++;
            draw = *(s32 *)(s + 4) >> 4;
            if (draw >= 0x100)
                draw = 0xFF;
            mark += ((D_0032C400[tie->b1D]->h38 + 3) >> 1) << 2;
            tie->b1C = draw;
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
            tie->h10 = occl;
            tie->h12 = i;
            m->r[3].f[3] = D_0032C400[tie->b1D]->f40;
            *(vu0_q *)tie = vu0_turn(D_0032C400[tie->b1D]->sphere.q, &m->r[0].q);
            scale = vec_len(m->r[0].q);
            scale = larger(scale, vec_len(m->r[1].q));
            scale = larger(scale, vec_len(m->r[2].q));
            tie->bounds.f[3] = D_0032C400[tie->b1D]->sphere.f[3] * scale;
            *(vu0_q *)tie = vu0_scale(tie->bounds.q, vu0_load_x(m->r[3].f[3]));
            *(vu0_q *)tie = vu0_add_xyz(tie->bounds.q, m->r[3].q);
            set_inverse_length((D_00222DE0 + i)->r[0].f, (D_00222DE0 + i)->r[0].q);
            set_inverse_length((D_00222DE0 + i)->r[1].f, (D_00222DE0 + i)->r[1].q);
            set_inverse_length((D_00222DE0 + i)->r[2].f, (D_00222DE0 + i)->r[2].q);
            *(u16 *)&tie->h18 = *(u16 *)s;
            s += 0x10;
        }
        func_00453608(heap, 0, mark - heap);
        heap = (char *)(((s32)mark + 0x3F) & 0xFFFFFFC0u);
    }

    /* tie groups */
    if (*(s32 *)(data + 0x20)) {
        s16 *s = (s16 *)(data + *(s32 *)(data + 0x20));
        s32 id = *s++;

        while (id != -1) {
            if (id < D_00222DE4) {
                Tie *tie = D_00222DD8 + id;
                TieClass *cls = D_0032C400[tie->b1D];
                s32 n = *s;
                s32 w = cls->h38 + 3;
                char *dst = cls->mark + (((w >> 1) * (id - cls->first)) << 2);

                if (n == (w & 0xFFFE))
                    func_00453718(dst, s + 1, n << 1);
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
            func_004537D0(base, (char *)(((s32)s + 0xF) & ~0xF), size);
    }
    if (D_00172160.f14 >= 2) {
        s32 i;

        if (D_00172160.f14 >= 3) {
            D_00222E58[0] = heap;
            heap += 0x80000;
        }
        if (D_00172160.f14 == 4) {
            D_00222E5C[0] = heap;
            heap += 0x80000;
        }
        for (i = 0; i < D_00172160.f14; i++) {
            if (i == 0) {
                D_00222E30[0] = D_00222DD8;
                D_00222E40[0] = D_00222DDC;
                D_00222E90[0] = (char *)D_00222E10;
            } else {
                D_00222E30[i] = (Tie *)heap;
                heap += D_00222DE4 << 5;
                heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
                if (D_00222DE4)
                    func_00453718(D_00222E30[i], D_00222DD8, D_00222DE4 << 5);
                D_00222E40[i] = D_00222E30[i] + D_00222DE4;
                D_00222E90[i] = heap;
                heap += 0x2000;
            }
            D_00222E60[i] = D_00222E04;
            D_00222E70[i] = D_00222E08;
            D_00222E80[i] = D_00222E0C;
        }
    }
    D_0023FF00.f88 = heap;

    /* the shrubs */
    {
        char *s = data + *(s32 *)(data + 0x14);
        s32 n = *(s32 *)s;
        s32 last;
        s32 i;
        s32 j;

        D_00222D4C = (Shrub *)heap;
        s += 0x10;
        D_00222D48 = n;
        heap += n << 5;
        if (n)
            func_00453608(D_00222D4C, 0, n << 5);
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        D_00222D54 = (Mtx *)heap;
        heap += D_00222D48 << 6;
        if (D_00222D48)
            func_00453608(D_00222D54, 0, D_00222D48 << 6);
        D_00222D58 = (u8 *)heap;
        heap += D_00222D48 * 0x60;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        if (D_00222D48)
            func_00453608(D_00222D58, 0, D_00222D48 * 0x60);
        last = -1;
        D_0021FAF0[1] = (s32)D_00222D58;
        D_00222D50 = D_00222D4C + D_00222D48;
        for (i = 0; i < D_00222D48; i++) {
            Shrub *shrub = D_00222D4C + i;
            Mtx *m = D_00222D54 + i;
            s32 cls;
            f32 a, b, scale, t, f;
            s32 w, h, r, g, bl;

            cls = func_L00_00666F80(*(s16 *)s);
            shrub->b1A = cls;
            if (cls != last) {
                last = cls;
                D_00329960[cls]->first = shrub;
                D_00329960[cls]->h16 = 0;
            }
            D_00329960[cls]->h16++;
            shrub->h18 = i;
            f = *(f32 *)(s + 4);
            shrub->h1E = 0xFFFF;
            t = larger(f, 16.0f);
            shrub->b1B = 0;
            shrub->f10 = t;
            if (D_00329960[cls]->p1C) {
                shrub->b17 = *D_00329960[cls]->p1C;
                shrub->f10 = larger(t, shrub->b17 + 24.0f);
            }
            m->r[0].q = *(vu0_q *)(s + 0x10);
            m->r[1].q = *(vu0_q *)(s + 0x20);
            m->r[2].q = *(vu0_q *)(s + 0x30);
            m->r[3].q = *(vu0_q *)(s + 0x40);
            m->r[3].f[3] = D_00329960[cls]->f20;
            set_w_bits(m->r[2].i, 0);
            s += 0x50;
            if (D_00329960[cls]->p1C && !((s32 *)D_00329960[cls]->p1C)[7]) {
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
            *(vu0_q *)shrub = vu0_turn(D_00329960[cls]->sphere.q, &m->r[0].q);
            scale = vec_len(m->r[0].q);
            scale = larger(scale, vec_len(m->r[1].q));
            b = vec_len(m->r[2].q);
            scale = larger(scale, b);
            shrub->bounds.f[3] = D_00329960[cls]->sphere.f[3] * scale;
            *(vu0_q *)shrub = vu0_scale(shrub->bounds.q, vu0_load_x(m->r[3].f[3]));
            *(vu0_q *)shrub = vu0_add_xyz(shrub->bounds.q, m->r[3].q);
        }
        j = 0;
        while (j < D_00222D48) {
            u16 *q = (u16 *)0x70000000;
            s32 k = 0;

            while (j < D_00222D48 && k < 0xFA0) {
                *q++ = j;
                k++;
                j++;
            }
            *q = 0xFFFF;
            func_004FE4A0();
            func_L00_00668B80((void *)0x70000000);
            func_004FE4D8();
        }
        {
            s32 c;

            for (c = 0; c < D_00222D48; c++) {
                u8 *q = D_00222D58 + c * 0x60;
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
                *(s32 *)&D_00222D54[c].r[1].i[3] = (b << 16) | (g << 8) | r;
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
            func_004537D0(base, (char *)(((s32)s + 0xF) & ~0xF), size);
    }

    /* occlusion */
    if (D_002222FC && *(s32 *)(data + 0x1C)) {
        s32 *q = (s32 *)(data + *(s32 *)(data + 0x1C));
        s32 *q0 = q;
        s32 n1 = q[0];
        s32 n2 = q[1];
        s32 n3 = q[2];
        s32 bad1 = 1;
        s32 bad2;

        q += 4;
        if (D_00222D94 != D_00247700.f18) {
            if (D_00247700.f18 == n1)
                bad1 = 0;
            D_00247700.f1C = bad1 == 0;
            q += n1 * 2;
        } else if (D_00222D94 == n1) {
            s32 i;

            bad1 = 0;
            for (i = 0; i < n1; i++) {
                if (D_00222D90[i].b3D != q[1])
                    bad1 = 1;
                q += 2;
            }
        } else {
            q += n1 * 2;
        }
        bad2 = 1;
        if (D_00222DDC - D_00222DD8 == n2) {
            s32 i;

            bad2 = 0;
            for (i = 0; i < n2; i++) {
                u16 id = q[1];

                if (D_00222DD8[i].h10 != id)
                    bad2 = 1;
                q += 2;
            }
        } else {
            q += n2 * 2;
        }
        D_002223F4 = (u16 *)heap;
        heap += n3 << 2;
        D_0021E994 = n3;
        heap = (char *)(((s32)heap + 0x3F) & 0xFFFFFFC0u);
        {
            u16 *p = D_002223F4;
            s32 i;

            for (i = 0; i < D_0021E994; i++) {
                *p++ = *(u16 *)q;
                q++;
                *p++ = *(u16 *)q;
                q++;
            }
        }
        if (bad1) {
            s32 i;

            for (i = 0; i < D_00222D94; i++)
                *(u16 *)&D_00222D90[i].h3A = 0x7F80;
        } else if (D_00222D94 != D_00247700.f18) {
            s32 i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                s32 w = q[0];

                D_00247700.f14[i] = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        } else {
            s32 i;

            q = q0 + 4;
            for (i = 0; i < n1; i++) {
                s32 w = q[0];

                *(u16 *)&D_00222D90[i].h3A = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        if (bad2) {
            Tie *tie;
            u16 *table;
            s32 i;

            table = (u16 *)(D_00222DE8 + 0xF0000);
            q = q0 + 4 + n1 * 2;
            func_00453608(table, 0xFFFEFFFE, 0x8000);
            for (i = 0; i < n2; i++) {
                if ((u32)q[i * 2 + 1] < 0x4000)
                    table[q[i * 2 + 1]] = q[i * 2];
            }
            for (tie = D_00222DD8; tie != D_00222DDC; tie++) {
                s32 id = tie->h10;

                if ((u32)id < 0x4000) {
                    s16 v = table[id];

                    if (v < 0)
                        *(u16 *)&tie->h10 = 0x7F80;
                    else
                        *(u16 *)&tie->h10 = ((v >> 3) << 8) | (1 << (v & 7));
                } else {
                    *(u16 *)&tie->h10 = 0x7F80;
                }
            }
        } else {
            s32 i;

            q = q0 + 4 + n1 * 2;
            for (i = 0; i < n2; i++) {
                s32 w = q[0];

                *(u16 *)&D_00222DD8[i].h10 = ((w >> 3) << 8) | (1 << (w & 7));
                q += 2;
            }
        }
        D_00222308 = 2;
    } else {
        Tie *tie;
        s32 i;

        for (tie = D_00222DD8; tie != D_00222DDC; tie++)
            *(u16 *)&tie->h10 = 0x7F80;
        for (i = 0; i < D_00222D94; i++)
            *(u16 *)&D_00222D90[i].h3A = 0x7F80;
        D_00222308 = 0;
        D_00247700.f1C = 0;
    }
    if (D_00172160.f14 >= 2) {
        s32 i;

        for (i = 1; i < D_00172160.f14; i++) {
            s32 j;

            for (j = 0; j < D_00222DE4; j++)
                *(u16 *)&D_00222E30[i][j].h10 = D_00222E30[0][j].h10;
        }
    }
    return heap;
}
