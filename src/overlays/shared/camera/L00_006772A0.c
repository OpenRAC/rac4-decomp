/* cflags: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q keys[1];
} Keys;

struct Scene {
    char pad0[0x30];
    vu0_q m[3];
    vu0_q pos;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s16 f80;
    s16 pad82;
    s16 f84;
    s16 pad86;
    s16 f88;
    char pad8A[6];
    s8 f90;
    char pad91[0x15F];
    u8 *mobys[1];
};
extern struct Scene scripted_scene;
extern s8 D_0023FC00[];
extern s32 D_0021DAD8;
extern f32 D_00222190;
extern s32 D_00222548[2];
s32 D_0021EC14 = 0xffffffff;
extern u8 *hero_by_player[];
extern u8 *D_0021DDCC;
extern s32 D_00171D38[];
extern f32 D_0021DE04;
extern s32 *hero_count_ptr;

extern void popup_queue_flush(s8 *);
extern s32 popup_queue_show_next(s8 *);
extern void func_0047F768(s32, s32);
extern void func_004E5590(void);
extern void func_L00_00598018(void);
extern void func_L00_005FEA98(void);
extern void func_L00_0066D760(void);
extern void func_L00_005CB508(void);
extern void func_L00_006EAB20(void);
extern void func_00490BC8(void);
extern f32 math_approach(f32 *, f32, f32);
extern s32 func_0048A290(void *, s32);
extern void func_001634A8(s32);
extern void func_001634F0(f32);
extern void func_00463E08(void);
extern void func_00463D70(s32);
extern s32 func_L00_006770B8(void);
extern void moby_update_pose(void *);
extern void moby_update_bounds(void *);
extern void moby_update_ground_shadow(void *);
extern void func_L00_00599710(void);
extern void func_004E0858(void);
extern void point_lights_update(void);
extern void shadow_offset_update(void);
extern void func_L00_00675FE0(void);
extern s32 func_00497958(s32);
extern s32 func_L00_0061F240(s32);
extern void func_L00_0061E178(void);
extern void func_00496928(s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(a), vu0_ones()), saved));
}

static __inline__ void copy_rows(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* Turns a point by a matrix in place and adds its last row. */
static __inline__ void transform(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn(*v, m);
    *v = vu0_add_xyz(*v, m[3]);
}

/* Puts an actor between two keys of its path and gives it the scene's matrix. */
static __inline__ void pose(u8 *moby) {
    s32 key = scripted_scene.f78 >> 1;
    f32 t = *(f32 *)(moby + 0x44) - (f32)key;
    vu0_q *keys = (vu0_q *)(key * 16 + *(s32 *)(moby + 0xAC));

    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(vu0_scale_xyz(keys[0], vu0_float_x(1.0f - t)), vu0_scale_xyz(keys[1], vu0_float_x(t)));
    transform((vu0_q *)(moby + 0x10), scripted_scene.m);
    copy_rows((vu0_q *)(moby + 0xC0), scripted_scene.m);
}

/* Runs one frame of an in-engine cutscene: advances the frame counters and fade, streams the
   next animation chunk, poses the scene mobys and lets a button press skip the scene. */
void func_L00_006772A0(void) {
    s32 skip;
    s32 ended;
    s32 camera_cut;
    s32 i;
    s32 chunk_frames;

    if (scripted_scene.f90 != 0) {
        return;
    }
    if (scripted_scene.f80 == 0) {
        popup_queue_flush(D_0023FC00);
        scripted_scene.f90 = 1;
        func_0047F768(0, 0);
        return;
    }
    if (scripted_scene.f80 < scripted_scene.f74 + 15) {
        s32 k = scripted_scene.f80 - 15;
        D_00222190 = (f32)(scripted_scene.f74 - k) * 0.06666667f;
    }
    func_004E5590();
    func_L00_00598018();
    func_L00_005FEA98();
    func_L00_0066D760();
    func_L00_005CB508();
    func_L00_006EAB20();
    func_00490BC8();
    scripted_scene.f78++;
    scripted_scene.f74++;
    if (scripted_scene.f74 < 30) {
        math_approach(&D_00222190, 0.0f, 0.040000003f);
        D_00222190 = D_00222190 < 1.0f ? D_00222190 : 1.0f;
    }
    if (scripted_scene.f74 >= scripted_scene.f88) {
        func_0048A290(D_00222548, D_0021EC14);
    }
    skip = 0;
    ended = scripted_scene.f74 >= scripted_scene.f80;
    if (scripted_scene.f74 >= 18 && D_00222190 == 0.0f) {
        s32 flags = D_0021DAD8;
        u8 *pad;
        s32 found = 0;
        s32 pressed;
        s32 n;
        u8 *player;

        pressed = 0;
        for (n = 0, player = hero_by_player[0]; n < 10; n++, player = hero_by_player[n]) {
            if (player != 0) {
                pad = *(u8 **)(player + 0x2F00);
                if (pad != 0) {
                    found = 1;
                    pressed |= *(s32 *)(pad + 0x1A4);
                }
            }
        }
        if (!found) {
            pressed |= *(s32 *)(D_0021DDCC + 0x1A4);
        }
        if (flags & 0x80) {
            skip = 0;
        } else {
            if ((flags & ~0xC0) == 2) {
                skip = 0;
            } else {
                s32 start = pressed & 0x800;

                skip = start != 0;
            }
        }
    }
    if (skip) {
        D_0021DAD8 &= ~0x80;
        D_0023FC00[0x64] = 1;
        popup_queue_flush(D_0023FC00);
        scripted_scene.f90 = 1;
        func_0047F768(0, 0);
    } else if (ended) {
        D_0021DAD8 &= ~0x80;
        scripted_scene.f90 = 1;
        if (popup_queue_show_next(D_0023FC00) == 0) {
            func_0047F768(0, 0);
        }
    } else {
        chunk_frames = 0x60;
        if (D_00171D38[0]) {
            chunk_frames = 0x50;
        }
        if (scripted_scene.f78 >= chunk_frames) {
            scripted_scene.f7C++;
            func_001634A8(1);
            func_00463E08();
            func_00463D70(scripted_scene.f7C + 1);
        }
        camera_cut = func_L00_006770B8();
        for (i = 0; i < scripted_scene.f84; i++) {
            struct Scene *scene = &scripted_scene;
            u8 *moby = scene->mobys[i];

            *(f32 *)(moby + 0x44) = (f32)scene->f78 * 0.5f;
            if (camera_cut != 0 && (scene->f78 & 1) && *(s16 *)(moby + 0xB4) == 0) {
                *(f32 *)(moby + 0x44) += 0.5f;
            }
            moby_update_pose(moby);
            pose(moby);
            *(u8 *)(moby + 0x56) = 0xFF;
            *(u16 *)(moby + 0x34) |= 0x100;
            moby_update_bounds(moby);
            if (*(u8 *)(moby + 0x66)) {
                if (scripted_scene.f7C != 0 && scripted_scene.f78 < 16) {
                    f32 d = distance(*(vu0_q *)moby, *(vu0_q *)(moby + 0xF0));

                    if (d < 20.0f) {
                        f32 s = (f32)scene->f78 * 0.0625f;

                        *(vu0_q *)moby = vu0_lerp_xyz(*(vu0_q *)(moby + 0xF0), *(vu0_q *)moby, vu0_float_x(s));
                        *(f32 *)(moby + 0xC) += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)(moby + 0xF0) = *(vu0_q *)moby;
                    *(u16 *)(moby + 0x34) |= 0x100;
                }
            }
            if (*(u8 *)(moby + 0x76)) {
                moby_update_ground_shadow(moby);
            }
        }
    }
    func_L00_00599710();
    func_004E0858();
    func_001634F0(D_0021DE04);
    point_lights_update();
    shadow_offset_update();
    func_L00_00675FE0();
    {
        s32 update_gui = 1;
        s32 k;

        if (func_00497958(0) != 3) {
            if (func_L00_0061F240(0) != 3) {
                update_gui = 0;
            }
        }
        if (update_gui) {
            func_L00_0061E178();
            for (k = 0; k < *hero_count_ptr; k++) {
                func_00496928(k);
            }
            func_00496928(4);
        }
    }
}
