/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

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
} D_00222B10;
extern f32 (*D_00222B18)[2];
extern Trail D_L01_003986E0[];
extern struct { s32 v; } D_0021DDB8;
extern struct { s32 n; } D_00223C08;
s32 D_002217E8 = 0x39;
f32 D_002217EC = 1.1f;
s32 D_002217F0 = 0x80;

extern Player *func_00511060(s32);
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DAB0(void *, s32);

static __inline__ s32 busy(Player *player) {
    return player->swing->anim >= 0x28 && player->swing->anim < 0x2C;
}

/* The vector turned by the matrix, held in a slot of its own. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Draws the trail behind the swung weapon: four quads per step, coloured by the step and moved by the matrix the swing
   started with. */
void func_L01_0045F968(Moby *moby) {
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
    player = func_00511060(moby->owner);
    if (player == 0) {
        return;
    }
    texture = D_002217E8;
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
    trail = &D_L01_003986E0[index];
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
        D_00223C08.n = D_0021DDB8.v;
    }
    frames = D_0021DDB8.v - D_00223C08.n;
    if (frames <= 0) {
        frames = 1;
    }
    vars->age += frames * trail->rate;
    D_00223C08.n = D_0021DDB8.v;
    if ((f32)(trail->count * 2) <= vars->age) {
        if ((u32)(player->swing->anim - 0x28) >= 4) {
            vars->age = 0.0f;
        }
        return;
    }
    func_0044D538(&D_00222B10, texture);
    func_0044D2B8(&D_00222B10, 0, 2, 1);
    vars->m[3] = player->swing->position;
    for (i = 0; i < trail->count; i++) {
        for (j = 0; j < 4; j++) {
            s32 vertex = trail->quads[i][j][0];
            s32 shade;
            s32 uv;
            f32 scroll;
            vu0_q grow = vu0_const_x(0x3FD9999A);

            if (i == key0) {
                D_00222B10.colors[j] = trail->colors[0][j];
            } else if (i == key1) {
                D_00222B10.colors[j] = trail->colors[1][j];
            } else if (i == key2) {
                D_00222B10.colors[j] = trail->colors[2][j];
            } else if (i == key3) {
                D_00222B10.colors[j] = trail->colors[3][j];
            } else {
                D_00222B10.colors[j] = D_002217F0 << 24 | 0x808080;
            }
            shade = ((s8 *)&D_00222B10.colors[j])[3];
            shade = shade * alpha;
            D_00222B10.colors[j] = shade << 24 | rgb;
            D_00222B10.verts[j] = transform(vu0_scale_xyz(trail->verts[vertex], grow), vars->m);
            uv = trail->quads[i][j][1];
            scroll = 1.0f - vars->age * trail->scroll;
            D_00222B18[j][0] = (trail->uvs[uv][0] - 0.5f) * D_002217EC + 0.5f;
            D_00222B18[j][1] = (trail->uvs[uv][1] - 0.5f) * D_002217EC + 0.5f + scroll;
        }
        func_0044DAB0(&D_00222B10, 1);
    }
}
