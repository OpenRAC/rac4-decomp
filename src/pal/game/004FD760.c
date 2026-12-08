#include "common.h"

typedef struct Object {
    u8 pad0[0xB8];
    struct Object *fB8;
    s16 fBC;
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    u8 pad1C[0x46 - 0x1C];
    u8 f46;
} Record;

typedef struct {
    u8 pad0[0x2318];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *f26E4;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 f2F10;
} Player;

typedef struct {
    u8 pad0[4];
    void (*f4)(void *, Player *, s32, s32, s32, s32);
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

extern Stats D_0020B500[];
extern Totals D_00329B00;
extern Player *D_003367B8[];
extern s32 D_0021EE54;
extern s32 D_0021EE58;

extern void *func_00476690(void *object);
extern s32 func_00476660(void *o);
extern s32 func_00510DE0(s32 arg0);
extern void *func_0046D428(s32 object_class, s32 selector, s32 unused);
extern s32 func_00472560(s32 a0);
extern s16 func_0054BD48(u8 *a0, s32 a1);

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

static inline void count_weapon(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f14[kind]++;
    }
}

static inline void count_team(void) {
    s32 idx = (D_0021EE54 == 0 && D_0021EE58 == 1) ? func_00472560(2) : 0;

    D_00329B00.fC[idx]++;
}

static inline void count_class(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f1F4[kind]++;
    }
}

static inline void count_special(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f24C[kind]++;
        D_0020B500[idx].f26C++;
    }
}

static inline void count_bonus(Player *pl, s32 kind) {
    s32 idx = pl->f2F10;

    if (idx < 2) {
        D_0020B500[idx].f25C[kind]++;
        D_0020B500[idx].f26C++;
    }
}

// If the root (fB8 chain) of obj's record f18 is class 0x23F7, hands its player and a class flag or slot f46 to
// handler 0x2682's f4 and bumps that player's counters; root 0x268B calls the handler's f10; else info f6A/f6E
// credits the first of the 10 players whose slot class is 7/8; otherwise bumps D_00329B00.fC[0 or func_00472560(2)].
void func_004FD760(void *obj, s32 flag) {
    Record *rec;
    Info *info;
    Player *pl;
    Handler *h;
    s32 kind;
    s32 i;
    Player **cursor;
    Player *other;

    rec = func_00476690(obj);
    info = (Info *)func_00476660(obj);
    if (rec == 0) {
        return;
    }

    if (rec->f18 != 0 && TOP(rec->f18) != NULL && TOP(rec->f18)->fBC == 0x23F7) {
        pl = (Player *)func_00510DE0((s32)TOP(rec->f18));
        if (pl != 0) {
            h = func_0046D428(0x2682, 0, 0x28);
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
                if (rec->f18->fBC == 0x2064 && flag != 0) {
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
            D_00329B00.fC[pl->f2F10]++;
        } else {
            count_team();
        }
        return;
    } else if (rec->f18 != 0 && TOP(rec->f18) != NULL && TOP(rec->f18)->fBC == 0x268B) {
        Handler *g = func_0046D428(0x2682, 0, 0x28);

        if (g != 0 && g->f10 != 0) {
            g->f10();
        }
        D_00329B00.fC[0]++;
        return;
    } else if (info != 0) {
        if (info->f6A != 0) {
            cursor = D_003367B8;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && func_0054BD48(other->f26E4, other->f2318) == 7) {
                    Handler *g = func_0046D428(0x2682, 0, 0x28);

                    if (g != 0 && g->f4 != 0) {
                        g->f4(obj, other, other->f2318, 0, 0, 0);
                    }
                    D_00329B00.fC[other->f2F10]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
        if (info->f6E != 0) {
            cursor = D_003367B8;
            other = *cursor;
            for (i = 0; i < 10; i++) {
                if (other != 0 && func_0054BD48(other->f26E4, other->f2318) == 8) {
                    Handler *g = func_0046D428(0x2682, 0, 0x28);

                    if (g != 0 && g->f4 != 0) {
                        g->f4(obj, other, other->f2318, 0, 0, 0);
                    }
                    D_00329B00.fC[other->f2F10]++;
                    return;
                }
                cursor++;
                other = *cursor;
            }
            return;
        }
    }
    count_team();
}
