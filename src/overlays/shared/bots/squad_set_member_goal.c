/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 kind;
    f32 radius;
} Size;

typedef struct {
    u8 pad0[0x28];
    Size *size;
} OtherVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    void *vars;
} Moby;

typedef struct {
    u8 pad0[0x18];
    s32 hidden;
    u8 pad1C[0x3C];
    Moby *ignored;
} Lead;

typedef struct {
    u8 pad0[0x1C];
    Lead *lead;
} LeadVars;

typedef struct {
    u8 pad0[0x8];
    s32 slots;
    u8 pad0C[0x1C];
    s32 count;
    u8 pad2C[0x84];
    vu0_q goals[5];
    Moby *list[52];
    Moby *members[1];
} Squad;

typedef struct {
    u8 pad0[0xB0];
    vu0_q goal;
} Spot;

typedef struct {
    u8 pad0[0xA8];
    f32 speed;
    u8 padAC[0x2528];
    s32 mode;
} Player;

extern u8 *squad_get(void);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 collision_hit_material(void);
extern Player *current_hero;

/* The way from one point to another, turned round. */
static __inline__ vu0_q offset(const vu0_q *from, const vu0_q *to) {
    return vu0_sub_xyz(*from, *to);
}


/* Sets the goal of one squad member: its given point, pushed away from the
 * other members that stand too near it. */
void squad_set_member_goal(s32 index, vu0_q point, s32 arg2, s32 avoid) {
    vu0_q distance[1];
    Squad *squad = (Squad *)squad_get();

    if (index >= 0 && index < squad->slots) {
        Lead *lead = ((LeadVars *)squad->members[index]->vars)->lead;
        Player *player = current_hero;
        vu0_q push;
        f32 speed;
        s32 kind;
        s32 near;
        s32 i;

        if (player->mode == 0xF) {
            speed = vu0_load_f(&player->speed);
        } else {
            speed = collision_ground_height(point, 2, 0, 4.0f, 4.0f);
        }
        if (speed <= 0.0f) {
            return;
        }
        kind = collision_hit_material();
        if (kind >= 0 && ((lead->hidden >> kind) & 1)) {
            return;
        }
        push = vu0_zero();
        near = 0;
        if (avoid) {
            for (i = 0; i < squad->count; i++) {
                if (squad->list[i] != lead->ignored && squad->list[i] != squad->members[index]) {
                    f32 gap;
                    Size *size = ((OtherVars *)squad->list[i]->vars)->size;

                    distance[0] = vu0_sum_xy(vu0_square(offset(&point, &squad->list[i]->pos)));
                    gap = vu0_read_x(distance[0]);
                    if (gap < size->radius) {
                        near++;
                        push = vu0_scale_xyz(vu0_sub_xyz(point, squad->list[i]->pos), vu0_float_x(sqrt_asm(size->radius / gap)));
                    }
                }
            }
        }
        if (near > 0) {
            push = vu0_scale_xyz(push, vu0_float_x(1.0f / near));
        }
        {
            vu0_q goal = vu0_add_xyz(point, push);
            ((Spot *)((u8 *)squad + index * 16))->goal = goal;
            goal = vu0_set_z(goal, vu0_float_x(speed));
            ((Spot *)((u8 *)squad + index * 16))->goal = goal;
            goal = vu0_set_w(goal, vu0_w_float(-speed));
            ((Spot *)((u8 *)squad + index * 16))->goal = goal;
        }
    }
}
