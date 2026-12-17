#include "common.h"

typedef struct Actor Actor;
typedef struct {
    u8 pad[0x3C];
    void (*notify)(Actor *, s32, s32, s32, s32);
} ActorOps;
typedef struct {
    u8 pad[0xBC];
    s16 type;
} Target;
struct Actor {
    u8 pad[0x14];
    ActorOps *ops;
    u8 pad18[0x392];
    s16 mode;
    u8 pad3AC[0x1AF8];
    s32 f1EA4;
    u8 pad1EA8[0x724];
    s32 action;
    u8 pad25D0[0x920];
    Target *target;
};
typedef struct { u8 pad[0x18]; s32 enabled; } Control;
typedef struct { u8 pad[0xB8]; Target *target; } Link;
typedef struct {
    u8 pad[0x68];
    s32 index;
    Control *control;
    Link *link;
    u8 pad74[4];
    f32 timer;
    u8 pad7C[0x34];
    Actor *actor;
} State;
typedef struct {
    u8 pad[0x20];
    u8 state;
    u8 pad21[15];
    u8 f30;
    u8 pad31[0x7B];
    State *data;
    u8 padB0[14];
    u8 flags;
} Obj;

extern Actor *D_003660F8[];
extern s32 D_00222D14;
extern void func_L01_0043B938(Obj *);
extern void func_L01_005A4680(Obj *);
extern s32 func_L01_005A4648(Obj *);
extern void func_L01_0043BB38(Obj *);
extern s32 func_004259E0(Obj *);
extern void func_00473A88(Obj *, s32, s32);

static inline s32 enter(Obj *o) {
    if ((o->flags ^ 1) & 1) {
        o->flags |= 1;
        return 1;
    }
    return 0;
}

/* Advance the four-state transition and update the linked actor. */
void func_L01_0043B5A0(Obj *o) {
    State *s;
    s32 i;

    if (o->state == 0) func_L01_0043B938(o);
    s = o->data;
    switch (o->state) {
    case 1:
        if (enter(o)) {
            func_L01_005A4680(o);
            o->f30 = 0;
            s->control->enabled = 1;
        }
        if (func_004259E0(o)) {
            func_00473A88(o, 2, -1);
            if (s->link->target && s->link->target->type == 0x23F7) {
                Actor **p = D_003660F8;
                Actor *a = *p;
                for (i = 0; i < 10; i++) {
                    if (a && a->target == s->link->target) s->actor = a;
                    /* Retail preloads the next slot even on the last iteration. */
                    a = *++p;
                }
            }
        }
        break;
    case 2:
        if (enter(o)) {
            func_L01_005A4648(o);
            s->control->enabled = 1;
        }
        if (s->actor) s->actor->mode = 2;
        if (!func_004259E0(o)) {
            func_00473A88(o, 4, -1);
        } else {
            s->timer += 0.03f;
            if (s->timer >= 1.0f) {
                s->timer = 1.0f;
                func_00473A88(o, 3, -1);
            }
        }
        func_L01_0043BB38(o);
        break;
    case 3:
        if (enter(o)) {
            func_L01_005A4648(o);
            s->control->enabled = 0;
        }
        if (s->actor) s->actor->mode = 2;
        if (!func_004259E0(o)) {
            func_00473A88(o, 4, -1);
            if (s->actor) {
                s->actor->f1EA4 = D_00222D14 + (s->index << 8);
                s->actor->ops->notify(s->actor, 0x23, 1, 0, 1);
            }
        }
        func_L01_0043BB38(o);
        break;
    case 4:
        if (enter(o)) {
            func_L01_005A4648(o);
            s->control->enabled = 1;
        }
        if (s->actor) s->actor->mode = 2;
        if (func_004259E0(o)) {
            func_00473A88(o, 2, -1);
        } else {
            if (s->actor) {
                if (s->actor->action == 0x23) goto update;
                if (s->actor->action == 0x24) goto update;
            }
            s->timer -= 0.03f;
            if (s->timer <= 0.0f) {
                s->timer = 0.0f;
                func_00473A88(o, 1, -1);
                s->actor = 0;
            }
        }
update:
        func_L01_0043BB38(o);
        break;
    }
}
