#include "common.h"
#include "object_record_lookup.h"

typedef f32 (*ObjectValueCallback)(void *object);
typedef s32 (*ObjectReadyCallback)(void *object);

typedef struct {
    ObjectValueCallback value;
    ObjectReadyCallback ready;
} ObjectQueryCallbacks;

typedef struct {
    ObjectValueCallback get_progress;
} ObjectProgressMethods;

typedef struct {
    u8 pad00[0xC];
    void *actor;
    const ObjectProgressMethods *methods;
} ObjectProgressState;

f32 func_L01_004CE3E0(void *object);
s32 func_L01_004D1040(void *object);

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    u8 *vars;
    u8 padB0[12];
    s16 id;
    u8 padBE[0x42];
} Object;

typedef struct {
    u8 pad0[0x88];
    u8 *(*get)(Object *);
} Hooks;

typedef struct {
    s32 total, pad4[3], other;
    u8 pad14[0xA0];
    s32 types[20];
    u8 pad104[0x114];
    s32 groups[9];
    u8 pad23C[0x64];
} Stats;

typedef struct {
    u8 pad0[0x5C];
    u16 hit1, pad5E, hit2, pad62, miss1, pad66, miss2;
} Accuracy;

typedef struct {
    u8 pad0[8];
    f32 previous[2];
    u8 pad10[0x24];
    s32 timeout;
    u8 accuracy, type, exclude, difficulty;
    u8 check, track, total, other, groups, alive, group;
    u8 pad43[5];
    s32 seconds, slot;
    u8 pad50[0x40];
    f32 limit;
    u8 *actor;
    u8 failed, ready;
} State;

extern Object *D_00222D14, *D_00222D2C;
extern s32 D_0021E824, D_0021E828, D_0021DF64, D_0021DDB8;
extern Stats D_0039DC08[2], D_0020B480[2];
extern Accuracy D_00359440;
extern u8 *func_00510BE8(s32);
typedef struct { u8 pad0[0x1D0]; Object *units[4]; } Squad;
extern Squad *func_0047D4E8(void);
extern s32 func_00472818(void *);

static inline s32 liveType(s32 player, s32 id) {
    return D_0020B480[player].types[id];
}

static inline s32 liveGroup(s32 player, s32 id) {
    return D_0020B480[player].groups[id];
}

static inline s32 liveTotal(s32 player) {
    return D_0020B480[player].total;
}

static inline s32 liveOther(s32 player) {
    return D_0020B480[player].other;
}

static inline Object *objectAt(s32 slot) {
    return (Object *)((u8 *)D_00222D14 + (slot << 8));
}

/* Check the objective against the saved statistics for both players. */
s32 func_L01_00497EC0(Object *moby)
{
    State *s = (State *)moby->vars;

    if (s->failed) return 0;
    if (s->check && (*(f32 *)(func_00510BE8(0) + 0x2E20) < s->previous[0] ||
                     *(f32 *)(func_00510BE8(1) + 0x2E20) < s->previous[1])) {
        s->failed = 1;
        return 0;
    }
    if (*(u16 *)&s->check) {
        if (s->actor) {
            if (*(f32 *)(s->actor + 0x2E8) < s->limit) {
                s->failed = 1;
                return 0;
            }
        } else {
            Object *obj;
            for (obj = D_00222D14; obj < D_00222D2C; ++obj) {
                Hooks *hooks = func_0046D428(obj->id, 6, 0xD0);
                if (hooks && hooks->get && hooks->get(obj) && *(void **)(hooks->get(obj) + 0x2B8)) {
                    s->actor = hooks->get(obj);
                }
            }
        }
    }
    if (s->total && (D_0039DC08[0].total != liveTotal(0) ||
                     D_0039DC08[1].total != liveTotal(1))) {
        s->failed = 1;
        return 0;
    }
    if (s->other && (D_0039DC08[0].other != liveOther(0) ||
                     D_0039DC08[1].other != liveOther(1))) {
        s->failed = 1;
        return 0;
    }
    if (s->type) {
        s32 i;
        for (i = 0; i < 20; ++i) {
            if (i != s->type && (D_0039DC08[0].types[i] != liveType(0, i) ||
                                 D_0039DC08[1].types[i] != liveType(1, i))) {
                s->failed = 1;
                return 0;
            }
        }
    }
    if (s->exclude && (D_0039DC08[0].types[s->exclude] != liveType(0, s->exclude) ||
                       D_0039DC08[1].types[s->exclude] != liveType(1, s->exclude))) {
        s->failed = 1;
        return 0;
    }
    if (s->groups) {
        s32 i;
        for (i = 0; i < 9; ++i) {
            if (D_0039DC08[0].groups[i] != liveGroup(0, i) ||
                D_0039DC08[1].groups[i] != liveGroup(1, i)) {
                s->failed = 1;
                return 0;
            }
        }
    }
    if (s->alive) {
        s32 i;
        if (!D_0021E824 && D_0021E828 == 1) return 1;
        for (i = 0; i < 4; ++i) {
            Object *unit = func_0047D4E8()->units[i];
            if (unit && *(f32 *)(unit->vars + 0x50) <= 0.0f) {
                s->failed = 1;
                return 0;
            }
        }
    }
    if (s->group) {
        s32 i;
        for (i = 0; i < 9; ++i) {
            if (i != s->group && (D_0039DC08[0].groups[i] != liveGroup(0, i) ||
                                  D_0039DC08[1].groups[i] != liveGroup(1, i))) {
                s->failed = 1;
                return 0;
            }
        }
    }
    if (s->slot != -1) {
        if (func_00472818(objectAt(s->slot))) {
            s->ready = 1;
        } else if (D_00222D14[s->slot].id == 0x20B5 && D_00222D14[s->slot].state == 3) {
            s->ready = 1;
        } else if (D_00222D14[s->slot].id == 0x2745 && D_00222D14[s->slot].state == 2) {
            s->ready = 1;
        }
    }
    if (!s->ready) return 0;
    s->ready = 0;
    if (s->timeout && (s32)(s->timeout * 60.0f) < D_0021DDB8) return 0;
    if (s->accuracy) {
        s32 hits = D_00359440.hit1 + D_00359440.hit2;
        if ((f32)hits / (hits + D_00359440.miss1 + D_00359440.miss2) < s->accuracy * 0.01f) return 0;
    }
    if (s->difficulty != 5 && s->difficulty != D_0021DF64) return 0;
    if (s->seconds) {
        Object *obj;
        for (obj = D_00222D14; obj < D_00222D2C; ++obj) {
            if (obj->id == 0x2116 && *(s16 *)(obj->vars + 0x84) < (s32)(s->seconds * 60.0f)) return 0;
        }
    }
    if (s->type && D_0039DC08[0].types[s->type] == liveType(0, s->type) &&
        D_0039DC08[1].types[s->type] == liveType(1, s->type)) return 0;
    /* The snapshot uses type here, while the live counters use group. */
    if (s->group && D_0039DC08[0].groups[s->type] == liveGroup(0, s->group) &&
        D_0039DC08[1].groups[s->type] == liveGroup(1, s->group)) return 0;
    return 1;
}
