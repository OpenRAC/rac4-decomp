/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Vars Vars;
typedef struct Object Object;

struct Object {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x38 - 0x36];
    u64 f38;
    u8 pad40[0xA8 - 0x40];
    void (*fA8)(Object *);
    Vars *fAC;
    u8 padB0[0xB8 - 0xB0];
    Object *fB8;
    s16 fBC;
};

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    u8 pad1C[0x26 - 0x1C];
    s16 f26;
    u8 pad28[0x3B - 0x28];
    u8 f3B;
    u8 pad3C[0x46 - 0x3C];
    u8 f46;
} Record;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x2318 - 0xB0];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *f26E4;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 f2F10;
} Player;

typedef struct {
    u8 pad0[4];
    void (*f4)(Object *, Player *, s32, s32, s32, s32);
    u8 pad8[0x10 - 0x8];
    void (*f10)(void);
} Handler;

typedef struct {
    u8 pad0[0x6A];
    u16 f6A;
    u8 pad6C[0x6E - 0x6C];
    u16 f6E;
} Info;

typedef struct {
    u8 pad0[0x14];
    s32 f14[(0x1F4 - 0x14) / 4];
    s32 f1F4[(0x24C - 0x1F4) / 4];
    s32 f24C[4];
    s32 f25C[4];
    s32 f26C;
    u8 pad270[0x2A0 - 0x270];
} Stats;

typedef struct {
    s32 pad0[3];
    s32 fC[26];
} Totals;

struct Vars {
    Record *f0;
    u8 pad4[0x50 - 0x4];
    Record f50;
    u8 pad98[0x1A4 - 0x50 - sizeof(Record)];
    Info f1A4;
    u8 pad214[0x224 - 0x1A4 - sizeof(Info)];
    u8 f224;
    u8 pad225;
    u16 f226;
    Object *f228;
    f32 f22C;
    u8 pad230[0x254 - 0x230];
    Object *f254;
    u8 pad258[0x270 - 0x258];
    s16 f270;
    s16 f272;
    Object *f274;
    u8 pad278[0x3F8 - 0x278];
    f32 f3F8;
};

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Object *f1C;
} Sound;

extern Stats D_0020B500[];
extern Totals D_00359440;
extern Player *D_003660F8[];
extern s32 D_0021DE98;
extern s32 D_0021F224;
extern s32 D_0021EE54;
extern s32 D_0021EE58;

extern s32 func_00511EB8(s32 arg0);
extern void *func_0046DD08(s32 object_class, s32 selector, s32 unused);
extern s16 func_0054BD48(u8 *a0, s32 a1);
extern void func_L01_004FD440(Object *, Vars *);
extern void func_L01_00572A68__pal(s32, s32, s32);
extern s32 func_L01_005007C0(Object *);
extern void func_L01_004FD980(Object *, s32);
extern void func_004732B8(Object *);
extern Sound *func_004546C8(s16);
extern void func_004E2A48(s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_0046C6B0(void *);
extern s32 func_L01_004FD730(Object *, Vars *);
extern void func_L01_004FF840(Object *);
extern s32 func_L01_004FDE40(Object *, Vars *);
extern void func_L01_004FDE50(Object *, Vars *);
extern s32 func_00453D80(void *);
extern void func_00474368(void *, s32, s32);
extern void func_L01_004FD760(Object *, Vars *);
extern s32 func_L01_004FE0A8(Object *, Vars *);
extern void func_L01_004FE2D8(Object *, Vars *, s32);
extern void func_L01_004FE970(Object *, Vars *, s32);
extern void func_L01_005AC970(void *, s32, s32);
extern void func_L01_004FFD68(Object *, Vars *);
extern s32 func_L01_00598028(void *, f32, f32, f32);

/* The last of the fB8 parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->fB8 != NULL \
     ? ((o)->fB8->fB8 != NULL \
        ? ((o)->fB8->fB8->fB8 != NULL \
           ? ((o)->fB8->fB8->fB8->fB8 != NULL \
              ? ((o)->fB8->fB8->fB8->fB8->fB8 != NULL \
                 ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                    ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                       ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL ? (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 : (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8) \
                       : (o)->fB8->fB8->fB8->fB8->fB8->fB8) \
                    : (o)->fB8->fB8->fB8->fB8->fB8) \
                 : (o)->fB8->fB8->fB8->fB8) \
              : (o)->fB8->fB8->fB8) \
           : (o)->fB8->fB8) \
        : (o)->fB8) \
     : (o))

/* Counts a kill with a weapon in the statistics of a local player. */
static inline void count_weapon(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f14[kind]++;
    }
}

/* Counts a kill by the class of the weapon. */
static inline void count_class(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f1F4[kind]++;
    }
}

/* Counts a kill with one of the special objects. */
static inline void count_special(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f24C[kind]++;
        D_0020B500[idx].f26C++;
    }
}

/* Counts a bonus kill. */
static inline void count_bonus(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f25C[kind]++;
        D_0020B500[idx].f26C++;
    }
}

/* The square root of the x lane; the sum and the root stay on the stack. */
static __inline__ vu0_q root_x(vu0_q sum) {
    vu0_q root, saved[2];

    root = vu0_sqrt(sum, saved);
    return root;
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q d = vu0_square(vu0_sub_xyz(a, b));

    return vu0_read_x(root_x(vu0_sum_lo_xyz(d, vu0_ones())));
}

/* Whether the sound of a handle is still playing for an object. */
static inline s32 is_playing(s16 handle, Object *obj) {
    s32 playing = 0;
    Sound *sound = func_004546C8(handle);

    if (sound != 0 && obj == sound->f1C) {
        playing = sound->f10 != 0;
    }
    return playing;
}

/* Stops the sound of a handle if it is still playing for an object. */
static inline void stop_sound(s16 *handle, Object *obj) {
    Sound *sound = func_004546C8(*handle);

    if (sound != 0 && obj == sound->f1C && sound->f10 != 0) {
        func_004E2A48(*handle);
        *handle = -1;
    }
}

/* Whether the object turned since old, or the one it rides on is moving. */
static inline s32 is_moving(Vars *vars, f32 old) {
    s32 moving = 0;

    if (old != vars->f22C || (vars->f228 != 0 && vars->f228->fAC->f3F8 != 0.0f)) {
        moving = 1;
    }
    return moving;
}

/* Credits the destruction of obj to the player who caused it. */
static inline void credit(Object *obj, Record *rec, Info *info) {
    Player *pl;
    Handler *h;
    s32 kind;
    s32 i;
    Player **cursor;
    Player *other;

    if (rec->f18 != 0 && TOP(rec->f18) != NULL && TOP(rec->f18)->fBC == 0x23F7) {
        pl = (Player *)func_00511EB8((s32)TOP(rec->f18));
        if (pl != 0) {
            h = func_0046DD08(0x2682, 0, 0x28);
            if (rec->f46 == 0 || rec->f46 == 0xFF) {
                if (rec->f18->fBC == 0x2052) {
                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, 0, 1, 0, 0);
                    }
                    count_special(pl, 0);
                }
                if (rec->f18->fBC == 0x253F) {
                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, 0, 0, 1, 0);
                    }
                    count_special(pl, 3);
                }
                if (rec->f18->fBC == 0x2064) {
                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, 0, 0, 0, 1);
                    }
                    count_special(pl, 1);
                    count_bonus(pl, 1);
                }
                if (rec->f18->fBC == 0x23FA) {
                    s32 slot = 1;

                    if (h != 0 && h->f4 != 0) {
                        h->f4(obj, pl, slot, 0, 0, 0);
                    }
                    count_weapon(pl, slot);
                }
            } else {
                kind = rec->f46;
                if (rec->f18->fBC == 0x1B35 && kind == 0xC8) {
                    kind = pl->f2318;
                }
                if (h != 0 && h->f4 != 0) {
                    h->f4(obj, pl, kind, 0, 0, 0);
                }
                count_weapon(pl, kind);
                if (func_0054BD48(pl->f26E4, kind) != 0) {
                    count_class(pl, func_0054BD48(pl->f26E4, kind));
                }
            }
            D_00359440.fC[pl->f2F10]++;
        }
        return;
    } else if (rec->f18 != 0 && TOP(rec->f18) != NULL && TOP(rec->f18)->fBC == 0x268B) {
        Handler *g = func_0046DD08(0x2682, 0, 0x28);

        if (g != 0 && g->f10 != 0) {
            g->f10();
        }
        D_00359440.fC[0]++;
        return;
    } else {
        if (info->f6A != 0) {
            cursor = D_003660F8;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && func_0054BD48(other->f26E4, other->f2318) == 7) {
                    Handler *g = func_0046DD08(0x2682, 0, 0x28);

                    if (g != 0 && g->f4 != 0) {
                        g->f4(obj, other, other->f2318, 0, 0, 0);
                    }
                    D_00359440.fC[other->f2F10]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
        if (info->f6E != 0) {
            cursor = D_003660F8;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && func_0054BD48(other->f26E4, other->f2318) == 8) {
                    Handler *g = func_0046DD08(0x2682, 0, 0x28);

                    if (g != 0 && g->f4 != 0) {
                        g->f4(obj, other, other->f2318, 0, 0, 0);
                    }
                    D_00359440.fC[other->f2F10]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
    }
}

/* Per-frame update of a destructible object: hint, destruction and credit, movement by state, sounds and drawing. */
void func_L01_004FC6B8(Object *obj) {
    Vars *vars = obj->fAC;
    f32 old;
    s32 turn;
    s32 i;

    if (obj->f20 == 0) {
        func_L01_004FD440(obj, vars);
        return;
    }
    if (D_0021DE98 == 6 && vars->f224 != 0 && D_0021F224 != 0 && (D_0021F224 & 1) == 0) {
        Player **cursor = D_003660F8;
        Player *pl = *cursor;

        for (i = 0; i < 10; i++) {
            if (pl != 0 && distance(pl->fA0, obj->f10) < 15.0f && D_0021EE54 == 0) {
                if (D_0021EE58 == 0) {
                    func_L01_00572A68__pal(0x2F45, 0x627, 2);
                } else if (D_0021EE58 == 1) {
                    func_L01_00572A68__pal(0x25A7, 2, 2);
                }
            }
            cursor++;
            pl = *cursor;
        }
    }
    if (func_L01_005007C0(obj)) {
        func_L01_004FD980(obj, 1);
        if (vars->f254 != 0) {
            Record *rec = &vars->f50;

            vars->f254->fAC->f0 = rec;
            vars->f254->f0 = obj->f0;
            vars->f254->f10 = vu0_add_z(vars->f254->f10, vu0_const_x(0x3F800000));
            func_004732B8(vars->f254);
            credit(obj, rec, &vars->f1A4);
        } else {
            func_004732B8(obj);
        }
        if (vars->f274 != 0) {
            vars->f274->f38 = obj->f38;
            vars->f274->f20 = 2;
            vars->f274->f34 &= ~2;
        }
        stop_sound(&vars->f270, obj);
        stop_sound(&vars->f272, obj);
        func_004E2EF0(5, 0, obj);
        func_0046C6B0(obj);
        return;
    }
    if (vars->f50.f3B == 1) {
        func_L01_004FD980(obj, 0);
        func_0046C6B0(obj);
        return;
    }
    if (obj == 0 || obj->f20 == 0xFE || obj->f20 == 0xFD) {
        func_L01_004FD980(obj, 0);
        obj->f34 |= 2;
        return;
    }
    if (func_L01_004FD730(obj, vars) == 0) {
        return;
    }
    old = vars->f22C;
    switch (obj->f20) {
    case 1:
        func_L01_004FF840(obj);
    case 2:
        if (func_L01_004FDE40(obj, vars)) {
            func_L01_004FDE50(obj, vars);
        }
        break;
    case 3:
        if (func_00453D80(&vars->f226)) {
            func_00474368(obj, 6, -1);
        }
        func_L01_004FD760(obj, vars);
        break;
    case 6:
        turn = func_L01_004FE0A8(obj, vars);
        func_L01_004FD760(obj, vars);
        func_L01_004FE2D8(obj, vars, turn);
        func_L01_004FE970(obj, vars, turn);
        func_L01_005AC970(obj, 6, -1);
        break;
    }
    if (is_moving(vars, old)) {
        if (!is_playing(vars->f270, obj)) {
            vars->f270 = func_004E2EF0(6, 4, obj);
        }
    } else {
        stop_sound(&vars->f270, obj);
    }
    if (vars->f50.f26 != 0) {
        if (vars->f50.f26 == 0x32) {
            func_004E2EF0(4, 0, obj);
        }
    }
    func_L01_004FFD68(obj, vars);
    if (vars->f228 != 0) {
        vars->f228->fA8(vars->f228);
    } else {
        func_L01_00598028(obj, 24.0f, -1.0f, 0.0f);
        if (vars->f274 != 0) {
            vars->f274->f38 = obj->f38;
        }
    }
}
