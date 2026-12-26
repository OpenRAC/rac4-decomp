/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s16 key[4];
    u32 colors[4][4];
    f32 rate;
    vu0_q *verts;
    s16 (*quads)[4][2];
    f32 (*uvs)[2];
    s16 count;
    f32 scroll;
} Trail;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x34];
    u8 anim;
    u8 pad55[0x6B];
    vu0_q m[3];
} Swing;

typedef struct {
    u8 pad0[0x2EF0];
    Swing *swing;
} Player;

typedef struct {
    vu0_q m[4];
    u8 pad40[0x30];
    f32 age;
    u8 pad74[4];
    s16 anim;
    u8 pad7A[5];
    u8 started;
} Vars;

typedef struct {
    u8 pad0[0x90];
    s32 owner;
    u8 pad94[0x18];
    Vars *vars;
} Moby;

extern struct {
    vu0_q *verts;
    u32 *colors;
} quad_corners;
extern f32 (*quad_uvs)[2];
extern Trail wrench_trails[];
extern struct { s32 v; } game_frame_count;
extern struct { s32 n; } wrench_trail_last_frame;
s32 wrench_trail_texture = 0x39;
f32 wrench_trail_uv_scale = 1.1f;
s32 wrench_trail_alpha = 0x80;

extern Player *guber_find_by_id(s32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);

static __inline__ s32 busy(Player *player) {
    return player->swing->anim >= 0x28 && player->swing->anim < 0x2C;
}

/* The vector turned by the matrix, held in a slot of its own. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Draws the trail behind the swung weapon: four quads per step, colored by the step and moved by
   the matrix the swing started with. */
void wrench_draw_swing_trail(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    Trail *trail;
    s32 texture;
    s32 index;
    s32 anim;
    u32 rgb;
    f32 alpha;
    s32 key0, key1, key2, key3;
    s32 frames;
    s32 i, j;

    if (vars == 0 || vars->age == 0.0f) {
        return;
    }
    player = guber_find_by_id(moby->owner);
    if (player == 0) {
        return;
    }
    texture = wrench_trail_texture;
    rgb = 0x808080;
    alpha = 1.0f;
    if (!busy(player)) {
        anim = vars->anim;
    } else {
        anim = player->swing->anim;
    }
    if (anim == 0x28) {
        vars->anim = anim;
        index = 0;
    } else if (anim == 0x29) {
        vars->anim = anim;
        index = 1;
    } else if (anim == 0x2A) {
        vars->anim = anim;
        index = 2;
    } else {
        vars->anim = 0x2B;
        index = 3;
        rgb = 0x408080;
        alpha = 0.7f;
    }
    trail = &wrench_trails[index];
    key0 = trail->key[0];
    key1 = trail->key[1];
    key2 = trail->key[2];
    key3 = trail->key[3];
    if (!vars->started && vars->age > 20.0f) {
        vu0_q *source = player->swing->m;

        vars->m[0] = source[0];
        vars->m[1] = source[1];
        vars->m[2] = source[2];
        vu0_store_unit(&vars->m[3]);
        vars->started = 1;
    }
    if (vars->age == 1.0f) {
        wrench_trail_last_frame.n = game_frame_count.v;
    }
    frames = game_frame_count.v - wrench_trail_last_frame.n;
    if (frames <= 0) {
        frames = 1;
    }
    vars->age += frames * trail->rate;
    wrench_trail_last_frame.n = game_frame_count.v;
    if ((f32)(trail->count * 2) <= vars->age) {
        if ((u32)(player->swing->anim - 0x28) >= 4) {
            vars->age = 0.0f;
        }
        return;
    }
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, 0, 2, 1);
    vars->m[3] = player->swing->position;
    for (i = 0; i < trail->count; i++) {
        for (j = 0; j < 4; j++) {
            s32 vertex = trail->quads[i][j][0];
            s32 shade;
            s32 uv;
            f32 scroll;
            vu0_q grow = vu0_const_x(0x3FD9999A);

            if (i == key0) {
                quad_corners.colors[j] = trail->colors[0][j];
            } else if (i == key1) {
                quad_corners.colors[j] = trail->colors[1][j];
            } else if (i == key2) {
                quad_corners.colors[j] = trail->colors[2][j];
            } else if (i == key3) {
                quad_corners.colors[j] = trail->colors[3][j];
            } else {
                quad_corners.colors[j] = wrench_trail_alpha << 24 | 0x808080;
            }
            shade = ((s8 *)&quad_corners.colors[j])[3];
            shade = shade * alpha;
            quad_corners.colors[j] = shade << 24 | rgb;
            quad_corners.verts[j] = transform(vu0_scale_xyz(trail->verts[vertex], grow), vars->m);
            uv = trail->quads[i][j][1];
            scroll = 1.0f - vars->age * trail->scroll;
            quad_uvs[j][0] = (trail->uvs[uv][0] - 0.5f) * wrench_trail_uv_scale + 0.5f;
            quad_uvs[j][1] = (trail->uvs[uv][1] - 0.5f) * wrench_trail_uv_scale + 0.5f + scroll;
        }
        draw_buffers_submit_quad(&quad_corners, 1);
    }
}
