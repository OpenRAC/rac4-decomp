/* Not matching yet: BYTES 95/2368 (tools/try_func.py func_L00_0066C2C8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x10];
    Vec4 pos;
    u8 state;
    u8 pad21[0x9F];
    vu0_q m[3];
} Owner;

typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
} Def;

typedef struct {
    u32 handle;
    Def *info;
    u8 pad08[4];
    s16 vol;
    u8 pad0E[2];
    u8 state;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    Owner *owner;
    Vec4 pos;
    vu0_q local_offset;
    s32 f40;
    u8 pad44[0x10];
    u32 flags;
    u8 pad58[2];
    s16 f5A;
    u8 pad5C[0x24];
} Slot;

typedef struct {
    s32 group_volume[6];
    u8 pad18[0x28];
    u8 reverb_type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 reverb_dirty;
    s32 f44;
    u8 pad48[0x48];
    s32 bank_handles[0x87];
    s32 reverb_depth;
    u8 pad2B0[0x10];
    Slot ent[52];
    u8 pad1CC0[0x60];
    s32 volume_dirty;
} Sound;

typedef struct {
    s32 x0, x4, x8, xC, x10;
} Rev;

extern u8 D_001D2200[];
extern s32 D_0021E818;
extern s32 D_002306E0;
extern s32 D_00222DF8;
extern f32 D_0021DE04;
extern s32 D_0021DDB4;
extern s32 D_0021DD88;
extern u8 D_00230280[];

extern s32 func_00157F98(void);
extern void func_004E04E0(void);
extern void func_0048A498(void *, f32);
extern void func_001595F8(s32, s32, s32, s32, s32);
extern void func_00159670(s32, s32, s32, s32);
extern void func_001585F8(s32, s32);
extern void func_00158630(s32, Rev *);
extern void func_00453608(void *, s32, s32);
extern s32 func_004E0248(void *, void *, void *, s32);
extern s32 func_004E02C0(void *, void *);
extern void func_001587E0(s32);
extern void func_00158920(s32, void *, void *);
extern void func_001589A8(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_00158780(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_004E2458();
extern void func_004E24A0();
extern void func_00489740(void);
extern void func_00439410(void);
extern void func_00439B28(void);

#define SND ((Sound *)D_001D2200)

static __inline__ void set_reverb(void) {
        if (SND->group_volume[2] < 5) {
            func_00158630(0, 0);
            func_00158630(1, 0);
        } else {
            Rev r;
            r.x0 = 6;
            r.x4 = 0x3B;
            r.x8 = 0x6666;
            r.xC = 0x8000;
            r.x10 = 0x8000;
            func_00158630(0, &r);
            r.x0 = 7;
            r.x4 = 0x3B;
            r.x8 = 0x8CCC;
            r.xC = 0x8000;
            r.x10 = 0x8000;
            func_00158630(1, &r);
        }
}

static __inline__ vu0_q rot_vec(vu0_q *m, vu0_q v, const vu0_q *t) {
    vu0_q x = m[0];
    vu0_q y;
    __asm__("lqc2 %1, 0x10(%3)\n\tvmulax.xyzw ACC, %0, %2x\n\tlqc2 %0, 0x20(%3)\n\tvmadday.xyzw ACC, %1, %2y\n\tvmaddaz.xyzw ACC, %0, %2z\n\tlqc2 %1, %4\n\tvmaddw.xyzw %0, $vf0, %2w\n\tvadd.xyz %0, %0, %1"
            : "+&j"(x), "=&j"(y) : "j"(v), "r"(m), "m"(*t));
    return x;
}

static __inline__ s32 is_above(f32 a, f32 b) {
    return a < b;
}

/* The per-frame sound update: applies pending reverb and group volume changes, moves and
   attenuates every active sound slot for each listener view, then starts, updates or stops the
   voices. Returns 0. */
s32 func_L00_0066C2C8(void) {
    f32 zero;
    s32 listener_count;
    s32 dim;
    s32 i;
    s32 ja, jb, jc, jd, je;
    u8 *p;
    u32 *actions;

    dim = D_002306E0;
    listener_count = D_0021E818 + 1;
    func_00157F98();
    zero = 0.0f;
    func_004E04E0();
    func_0048A498(&D_00222DF8, D_0021DE04);
    if (SND->reverb_dirty & 8) {
        func_001595F8(2, 0, 0, 0, 0);
    } else if (SND->reverb_dirty & 0x13) {
        func_001595F8(2, SND->reverb_type, SND->reverb_depth, SND->reverb_delay, SND->reverb_feedback);
    } else if (SND->reverb_dirty & 4) {
        func_00159670(2, SND->reverb_depth, 0xC, 3);
    }
    SND->reverb_dirty = 0;
    if (SND->volume_dirty & 2) {
        s32 v = SND->group_volume[1];
        if (dim) {
            v = v * 3 / 5;
        }
        SND->group_volume[1] = v;
        func_001585F8(1, v);
    }
    if (SND->volume_dirty & 1) {
        func_001585F8(0, SND->group_volume[0]);
    }
    if (SND->volume_dirty & 8) {
        func_001585F8(3, SND->group_volume[3]);
    }
    if (SND->volume_dirty & 0x10) {
        func_001585F8(4, SND->group_volume[4]);
    }
    if (SND->volume_dirty & 4) {
        set_reverb();
        func_001585F8(6, SND->group_volume[2]);
        func_001585F8(7, SND->group_volume[2]);
        func_001585F8(8, SND->group_volume[2]);
    }
    if (SND->volume_dirty & 0x20) {
        func_001585F8(5, SND->group_volume[5]);
    }

    {
    s32 *listener_volumes[8];
    s32 share[4];
    actions = (u32 *)0x70000000;
    p = (u8 *)0x70000000 + 0xD0;
    for (ja = 0; ja < listener_count; ja++) {
        listener_volumes[ja] = (s32 *)p;
        p += 0xD0;
    }
    func_00453608((void *)0x70000000, 0, p - (u8 *)0x70000000);

    for (i = 0; i < 52; i++) {
        Owner *obj;
        s32 owner_gone;
        s32 mode;

        if (SND->ent[i].state != 7) {
            if (SND->ent[i].handle == 0) {
                continue;
            }
            if (SND->ent[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        obj = SND->ent[i].owner;
        owner_gone = 0;
        if (obj != 0) {
            u8 st = obj->state;
            if (st == 0xFE) {
                goto is_dead;
            }
            if (st == 0xFD) {
            is_dead:
                owner_gone = 1;
            }
        }
        if (owner_gone) {
            SND->ent[i].owner = 0;
        }
        if (SND->ent[i].state == 4 || (SND->ent[i].state != 6 && owner_gone && SND->ent[i].info->f18 != 0)) {
            actions[i] = 0x20;
        } else if (mode = D_0021DDB4, mode == 0 || mode == 2 || mode == 6 || SND->ent[i].state == 7) {
        if (SND->ent[i].owner != 0 && !(SND->ent[i].flags & 8)) {
            if (SND->ent[i].flags & 0x40) {
                vu0_q x = rot_vec(obj->m, SND->ent[i].local_offset, (vu0_q *)&obj->pos);
                *(vu0_q *)&SND->ent[i].pos = x;
            } else {
                vu0_q v = *(vu0_q *)&SND->ent[i].pos;
                v = vu0_sub_z(v, vu0_const_x(0x3F800000));
                *(vu0_q *)&SND->ent[i].pos = v;
                v = *(vu0_q *)&SND->ent[i].owner->pos;
                *(vu0_q *)&SND->ent[i].pos = v;
                v = vu0_add_z(v, vu0_const_x(0x3F800000));
                *(vu0_q *)&SND->ent[i].pos = v;
            }
        }
        {
            if (!(SND->ent[i].flags & 0x10)) {
                for (jb = 0; jb < listener_count; jb++) {
                    share[jb] = func_004E0248(&SND->ent[i], &SND->ent[i].pos, D_00230280 + jb * 0x470, 1);
                    listener_volumes[jb][i] = share[jb] * SND->ent[i].vol / 1024;
                }
                if (!(SND->ent[i].info->f19 & 2)) {
                    actions[i] |= 8;
                }
            } else {
                for (jc = 0; jc < listener_count; jc++) {
                    share[jc] = 0x400;
                    listener_volumes[jc][i] = SND->ent[i].vol;
                }
            }
            if (dim && !(SND->ent[i].info->f19 & 4) && (u8)is_above(zero, SND->ent[i].pos.z)) {
                for (jd = 0; jd < listener_count; jd++) {
                    listener_volumes[jd][i] /= 2;
                }
            }
            actions[i] |= 1;
            {
                s32 audibility_total = 0;
                s32 volume_total = 0;
                for (je = 0; je < listener_count; je++) {
                    audibility_total += share[je];
                    volume_total += listener_volumes[je][i];
                }
                audibility_total = audibility_total > 0x400 - D_0021DD88 ? 0x400 - D_0021DD88 : audibility_total;
                volume_total = volume_total > 0x400 - D_0021DD88 ? 0x400 - D_0021DD88 : volume_total;
                if (audibility_total < 0x20 && volume_total < 0x20 && (SND->ent[i].flags & 4)) {
                    actions[i] = 0x20;
                }
            }
        }
        } else {
            actions[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        u32 f;
        u32 h;
        if (actions[i] == 0) {
            continue;
        }
        h = SND->ent[i].handle;
        SND->ent[i].handle = 0xFFFFFFFF;
        f = actions[i];
        if (f & 0x20) {
            if (SND->ent[i].state == 7) {
                SND->ent[i].owner = 0;
                SND->ent[i].f40 = 0;
                SND->ent[i].state = 0;
                continue;
            }
            func_001587E0(h);
            SND->ent[i].state = 6;
            func_00158920(h, func_004E24A0, &SND->ent[i]);
            SND->ent[i].f5A = SND->ent[i].f13;
        } else if (f & 0x10) {
            func_00158920(h, func_004E24A0, &SND->ent[i]);
            SND->ent[i].f5A = SND->ent[i].f13;
        } else {
            s32 f14 = SND->ent[i].f14;
            s32 mode = f14 ? 0x11 : 1;
            s32 f18 = SND->ent[i].f18;
            s32 pan = 0;
            s32 aux = 0;
            s32 sum;
            s32 k;
            Def *info;
            if (f18) {
                aux = f18;
                mode |= 8;
            }
            if (f & 2) {
                mode |= 6;
                pan = func_004E02C0(&SND->ent[i], &SND->ent[i].pos);
            }
            sum = 0;
            for (k = 0; k < listener_count; k++) {
                sum += listener_volumes[k][i];
            }
            sum = sum > 0x400 - D_0021DD88 ? 0x400 - D_0021DD88 : sum;
            if (SND->ent[i].state != 7) {
                func_001589A8(h, mode, sum, pan, aux, f14, func_004E24A0, &SND->ent[i]);
                SND->ent[i].f5A = SND->ent[i].f13;
            } else {
                info = SND->ent[i].info;
                if (info == 0 || SND->bank_handles[info->f1C] == -1 || SND->bank_handles[info->f1C] == 0) {
                    SND->ent[i].owner = 0;
                    SND->ent[i].f40 = 0;
                    SND->ent[i].state = 0;
                } else {
                    SND->ent[i].state = 1;
                    func_00158780(SND->bank_handles[info->f1C], info->f1A, sum, pan, aux, f14, func_004E2458, &SND->ent[i]);
                }
            }
        }
    }
    }
    func_00489740();
    func_00439410();
    func_00439B28();
    func_00157F98();
    SND->f44 = 0;
    return 0;
}
