#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby Moby;

typedef struct Ent {
    s32 x0;
    Moby *x4;
} Ent;

typedef struct Vars {
    u8 _p0[0x670];
    u8 x670;
    u8 _p671;
    u8 x672;
    u8 x673;
    u8 _p674[0x6A4 - 0x674];
    s16 x6A4;
    s16 x6A6;
    u8 _p6A8[0x6B8 - 0x6A8];
    s32 x6B8;
    Ent *x6BC;
} Vars;

struct Moby {
    u8 _p0[0x10];
    u128 x10;
    u8 state;
    u8 _p21[0x67 - 0x21];
    u8 x67;
    u8 previous_state;
    u8 state_type;
    u16 state_frames;
    u8 _p6C[0xAC - 0x6C];
    Vars *pvars;
    u8 _pB0[0xBC - 0xB0];
    s16 class_id;
};

typedef struct Hook {
    u8 _p0[0xC];
    void (*xC)(Moby *, Moby *);
} Hook;

typedef struct Game {
    u8 _p0[0x2FB8];
    u8 x2FB8;
} Game;

typedef struct Info {
    s32 x0;
    s32 x4;
    u8 _p8[0x18];
} Info;

extern Game *D_L01_0021E888;
extern Moby *sphere_hit_mobys_full[];
extern Info D_003B7D90[];

extern Ent *squad_get_member_command(s32);
extern Ent *squad_command_claim(Moby *, Ent *);
extern void squad_command_release_pal(Moby *, Ent *, s32);
extern void squad_command_clear_pal(Moby *, Ent *);
extern void squad_bot_say_order_line(Moby *, s32);
extern void func_00474368(void *, s32, s32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 coll_test_sphere(u128 *, s32, Moby *, u128 *, f32);
extern s32 message_request_pal(s16, s16, s16, void *, f32, f32, f32, f32);

void squad_bot_update_orders(Moby *o)
{
    Vars *v = o->pvars;
    Ent *e;
    Ent *n;
    s32 i;
    s32 cnt;

    if (v->x670 != 0 && o->state != 0x13) return;
    e = squad_get_member_command(v->x672);
    if (e == NULL) return;
    if (o->state_type == 7) {
        if (e->x0 != 9) return;
        if (o->state_frames < 3) return;
        v->x6BC = squad_command_claim(o, e);
        func_00474368(o, 0x17, 6);
        return;
    }
    if (o->state == 0xE) return;
    if (e->x0 == 1) {
        Ent *c = v->x6BC;
        if (c != NULL) {
            if (o->state == 0x13) {
                if (o->x67 < 5) o->x67 = 2;
                return;
            }
            if (o->state == 0x12 && c->x4 != NULL && c->x0 == 0xA) {
                Hook *h = class_vtable_get_pal(c->x4->class_id, 5, 0x10);
                if (h != NULL) {
                    h->xC(v->x6BC->x4, o);
                }
            }
            squad_command_clear_pal(o, v->x6BC);
            v->x6BC = NULL;
        }
        if (v->x6A6 == 0) {
            squad_bot_say_order_line(o, 1);
        }
        v->x6A6 = 500;
        return;
    }
    if (o->state_type == 6) return;
    if (o->state_type == 3) return;
    if (v->x6BC != NULL) {
        squad_command_release_pal(o, v->x6BC, 0);
        v->x6BC = NULL;
    }
    v->x6BC = squad_command_claim(o, e);
    if (v->x6BC == NULL) return;
    if (v->x6BC->x0 == 0xA) {
        cnt = coll_test_sphere(&v->x6BC->x4->x10, 1, o, NULL, 2.0f);
        for (i = 0; i < cnt; i++) {
            s16 id = sphere_hit_mobys_full[i]->class_id;
            if (id == 0x2722 || id == 0x2054 || id == 0x2064 || id == 0x205E) {
                message_request_pal(0x354B, -1, 3, o, 0.0f, 1.0f, 0.0f, 64.0f);
                squad_command_clear_pal(o, v->x6BC);
                v->x6BC = NULL;
                return;
            }
        }
    }
    if (v->x6BC->x0 == 0xC && D_L01_0021E888->x2FB8 == 0) {
        squad_command_clear_pal(o, v->x6BC);
        v->x6BC = NULL;
        return;
    }
    squad_bot_say_order_line(o, v->x6BC->x0);
    switch (v->x6BC->x0) {
    case 7:
        func_00474368(o, 8, 6);
        break;
    case 2:
        func_00474368(o, 0xD, 6);
        break;
    case 3:
        func_00474368(o, 0xF, 6);
        break;
    case 4:
        func_00474368(o, 0xC, 6);
        break;
    case 5:
        func_00474368(o, 0x10, 6);
        break;
    case 6:
        func_00474368(o, 0x13, 6);
        break;
    case 8:
        func_00474368(o, 0x11, 6);
        break;
    case 10:
        func_00474368(o, 0x12, 6);
        break;
    case 11:
        func_00474368(o, 0x14, 6);
        break;
    case 12:
        func_00474368(o, 0x15, 6);
        break;
    default:
        squad_command_clear_pal(o, v->x6BC);
        v->x6BC = NULL;
        break;
    }
    n = v->x6BC;
    if (n != NULL) {
        v->x6B8 = D_003B7D90[n->x0].x4;
        v->x673 = *(u8 *)n;
        v->x6A4 = 0;
    }
}
