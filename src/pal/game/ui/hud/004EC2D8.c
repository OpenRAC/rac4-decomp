/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q fA0;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Player;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x13];
    u16 flags;
} Object;

typedef struct {
    vu0_q origin, matrix[3], direction;
} Saved;

typedef struct {
    s16 mode, duration;
    f32 step;
    s16 item, slot;
    u8 fC, fD;
    s16 fE;
    vu0_q position, rotation;
    u8 f30, active, f32, f33;
    s16 f34, f36;
    f32 f38, f3C;
    u8 f40, pad41[0xF];
    Saved saved;
    u8 fA0, padA1[3];
    s32 fA4;
    Object *objects[4];
    s32 args[4], fC8, fCC;
    f32 fD0;
} Menu;

typedef struct {
    vu0_q rows[3];
} Matrix;

typedef struct {
    vu0_q origin, direction, matrix[3];
} Camera;

typedef struct {
    u8 pad000[0x150];
    f32 f150, f154, f158;
} CameraState;

typedef struct {
    u8 pad000[0xB0];
    f32 fB0;
    u8 padB4[0x25C - 0xB4];
    s32 f25C, f260, f264;
} View;

extern Menu D_00327A60;
extern Camera camera_position;
extern View D_L01_0023FF40;
extern s32 D_00172048[];
extern s32 D_0021EE4C, D_0021EE50;
extern s32 D_0021F258;
extern u32 D_0021F3D4;
extern s32 D_00220A7C;
extern f32 D_002212D0;
extern s32 D_0022121C;
extern s32 D_00221320;
extern s32 D_L01_00222BA4;
extern s32 D_002215D0;
extern u8 D_00221F98;
extern s32 D_003DB6E8[];
extern s32 D_003DB718[];
s32 D_002208E4 = 0;
s32 D_002208E8 = 0;
s32 D_00220900 = 20;
s32 D_00220904 = 25;
s32 D_00220908 = 40;
s32 D_0022090C = 160;
s32 D_0022095C = 0;
s32 D_00220960 = 0x4D2;
s32 D_00220964 = 0x11D7;
s32 D_00220968 = 0;

extern void func_0043A710(s32, s32, s32, f32, f32, f32, f32);
extern void func_004481E8(void);
extern void func_004492A8(s32);
extern void func_004493D8(void);
extern void func_00449A28(void *, void (*)(void), void *);
extern s32 timer_tick_short(s16 *);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void gfx_set_fill_color(s32, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 func_0047FEB0(s32, s32, s32, s32, s32);
extern s32 func_0048ACE8(s32 *, s32, s32 *);
extern s32 func_0048AD48(s32 *, s32);
extern s32 func_0048ADB0(void *, u32, f32);
extern void func_004E3BB0(s32);
extern void func_004EC208(Object *);
extern void func_004ECD38(void);
extern void func_004ED3F8(void);
extern void func_004EE0D0(void);
extern void func_004EE6C0(void);
extern void func_004EEC80(void);
extern void func_004EED20(void);
extern Player *func_00511CC0(s32);
extern f32 func_00549900(s32, s32, s32, s32);
extern s32 func_00549A30(s32, s32);

/* Joins the two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether a sound is in its fourth state. */
static __inline__ s32 loaded(s32 id) {
    s32 status;
    s32 done = 0;

    if (func_0048ACE8(&D_002215D0, id, &status)) {
        done = status == 4;
    }
    return done;
}

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Puts the camera back where it was. */
static __inline__ void restore(void) {
    set_vec(&camera_position.origin, &D_00327A60.saved.origin);
    *(Matrix *)camera_position.matrix = *(Matrix *)D_00327A60.saved.matrix;
    set_vec(&camera_position.direction, &D_00327A60.saved.direction);
}

/* Turns the camera's angles back to zero. */
static __inline__ void face_forward(CameraState *camera) {
    D_002212D0 = camera->f150 = camera->f154 = camera->f158 = 0.0f;
}

/* Moves the camera between the player's eyes and the place it had before. */
static __inline__ vu0_q between(vu0_q to, vu0_q from, f32 angle) {
    return vector_lerp(to, from, (1.0f - math_cos(angle)) * 0.5f);
}

/* While the camera was moved, brings it one step nearer to where it belongs. */
static __inline__ void ease_camera(Player *player) {
    if (D_00327A60.fA0) {
        vu0_q *place = &camera_position.origin;
        vu0_q eye = player->fF0;

        eye = vu0_add_z(eye, vu0_float_x(vec_z(eye) - vu0_lane_z(player->fA0)));
        *place = between(eye, D_00327A60.saved.origin, D_00327A60.duration * 3.14159274f / D_00220900);
    }
}

/* Runs the weapon level-up screen: loads it, shows the weapon, moves through its parts and puts the camera back. */
void func_004EC2D8(Player *player) {
    s32 item;
    s32 slot;
    s32 next;

    func_004492A8(0);
    if (player == 0) {
        player = func_00511CC0(0);
    }
    item = D_00327A60.item;
    slot = D_00327A60.slot;
    next = slot + 1;
    D_00220960 = func_00549900(item, slot, 0, 1) * 100.0f;
    D_00220964 = func_00549900(item, next, 0, 1) * 100.0f;
    D_00220960 = func_00549A30(item, slot);
    D_00220964 = func_00549A30(item, next);
    if (D_00327A60.objects[0] != 0 && D_00327A60.objects[0]->state != 0xFE && D_00327A60.objects[0]->state != 0xFD && D_00327A60.mode > 0) {
        if (D_00327A60.f32) {
            D_00327A60.f36++;
        } else if (timer_tick_short(&D_00327A60.f36)) {
            D_00327A60.f32 = 1;
        }
        if (D_00327A60.f36 >= 17) {
            D_00327A60.f32 = 0;
        }
        D_00327A60.f3C = D_00327A60.f36 / 17.0f;
        if (timer_tick_short(&D_00327A60.f34) == 0) {
            D_00327A60.f38 = D_00327A60.f34 / 110.0f;
            D_00221F98 = 0;
            func_00449A28(&D_0022121C, func_004ECD38, D_00327A60.objects[0]);
        } else {
            D_00221F98 = 1;
            func_00449A28(&D_0022121C, func_004ED3F8, D_00327A60.objects[0]);
        }
        func_00449A28(&D_00221320, func_004EE0D0, 0);
        if (next < 10) {
            func_00449A28(&D_0022121C, func_004EE6C0, 0);
        }
    }
    switch (D_00327A60.mode) {
    case 0:
        if (timer_tick_short(&D_00327A60.duration) && (D_002208E4 == 0 || loaded(D_0021F3D4) || D_002208E8++ >= 16)) {
            vu0_q x, y, z;

            if (loaded(D_0021F3D4) && D_002208E4 != 0) {
                func_0048AD48(&D_002215D0, D_0021F3D4);
                D_002208E4 = 0;
            }

            D_002208E8 = 0;
            D_00327A60.fA4 = D_00220A7C;
            D_00327A60.mode = 1;
            D_00220A7C = 0;
            z = vu0_rotated_axis();
            camera_position.matrix[2] = z;
            y = vu0_rotate_lanes(z);
            camera_position.matrix[1] = y;
            x = vu0_rotate_lanes(y);
            camera_position.origin = vu0_set_xyz(camera_position.origin, join(vu0_pair_const_q(0x41C80000, 0x41C80000), vu0_pair_const_q(0x44610000, 0)));
            camera_position.matrix[0] = x;
            face_forward((CameraState *)((u8 *)&camera_position - 0x140));
            D_00327A60.fE = 0;
            D_00327A60.duration = frames_50(D_00220904);
            D_00327A60.step = 1.0f / D_00220904;
            D_L01_0023FF40.fB0 = math_sin(0.55501467f) / math_cos(0.55501467f);
            func_004481E8();
            {
                s32 i;

                for (i = 0; i < 4; i++) {
                    Object *object = D_00327A60.objects[i];

                    if (object != 0 && object->state != 0xFE && object->state != 0xFD) {
                        object->flags &= ~0x41;
                    }
                }
            }
        } else {
            ease_camera(player);
            func_00449A28(&D_L01_00222BA4, func_004EED20, 0);
        }
        break;
    case 1:
        func_004EEC80();
        if (timer_tick_short(&D_00327A60.duration)) {
            D_00327A60.mode = 2;
            D_00327A60.duration = frames_50(D_00220908);
            D_00327A60.step = 1.0f / D_00220908;
            D_00327A60.f30 = 0;
            D_00327A60.f40 = 0;
        } else {
            func_00449A28(&D_L01_00222BA4, func_004EED20, 0);
        }
        break;
    case 2:
        func_004EEC80();
        if (timer_tick_short(&D_00327A60.duration)) {
            D_00327A60.duration = 2;
            D_00327A60.step = 1.0f / 2;
            D_00327A60.mode = 3;
        }
        break;
    case 3:
        func_004EEC80();
        if (timer_tick_short(&D_00327A60.duration)) {
            D_00327A60.duration = 10;
            D_00327A60.step = 1.0f / 10;
            D_00327A60.mode = 4;
        }
        break;
    case 4:
        func_004EEC80();
        if (timer_tick_short(&D_00327A60.duration)) {
            D_00327A60.duration = frames_50(D_0022090C);
            D_00327A60.step = 1.0f / frames_50(D_0022090C);
            D_00327A60.mode = 5;
        }
        break;
    case 5:
        func_004EEC80();
        if (timer_tick_short(&D_00327A60.duration)) {
            D_00327A60.duration = frames_50(D_00220900);
            D_00327A60.step = 1.0f / frames_50(D_00220900);
            D_00327A60.mode = 6;
        }
        break;
    case 6:
        func_004EEC80();
        if (timer_tick_short(&D_00327A60.duration)) {
            D_00327A60.duration = 0;
            D_00327A60.step = 1.0f / frames_50(D_00220900);
            D_00327A60.fE = 1;
            {
                s32 i;

                for (i = 0; i < 4; i++) {
                    if (D_00327A60.objects[i] != 0 && D_00327A60.objects[i]->state != 0xFE && D_00327A60.objects[i]->state != 0xFD) {
                        func_004EC208(D_00327A60.objects[i]);
                        D_00327A60.objects[i] = 0;
                    }
                }
            }
            {
                s32 i;

                for (i = 3; i >= 0; i--) {
                    D_00327A60.objects[i] = 0;
                }
            }
            func_0048ADB0(&D_002215D0, D_0021F3D4, 0.0f);
            restore();
            D_002212D0 = D_00327A60.fD0;
            D_00172048[0] = D_00327A60.fC8;
            D_00172048[1] = D_00327A60.fCC;
            D_00220A7C = D_00327A60.fA4;
            func_0043A710(0, 0, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
            D_0021F258 = 0xE0;
            func_004E3BB0(1);
            D_00327A60.mode = 7;
        } else {
            func_00449A28(&D_L01_00222BA4, func_004EED20, 0);
        }
        break;
    case 7:
        {
            s32 i;

            for (i = 0; i < 5; i++) {
                D_003DB6E8[i] = 0;
                D_003DB718[i] = 0;
            }
        }
        D_0022095C = 0;
        D_00220968 = 0;
        ease_camera(player);
        if (D_00327A60.duration++ >= frames_50(D_00220900)) {
            restore();
            D_0021EE4C = D_0021EE50;
            func_0047FEB0(0, 2, 0, 0, 0);
            gfx_set_fill_color(D_L01_0023FF40.f25C, D_L01_0023FF40.f260, D_L01_0023FF40.f264);
        } else {
            func_00449A28(&D_L01_00222BA4, func_004EED20, 0);
        }
        break;
    }
    func_004493D8();
}
