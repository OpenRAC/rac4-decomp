/* cflags: -mvu0-use-vf0-vf5 @divpad -malign-jumps=2 -malign-loops=2 */
/* PAL version of func_L01_0050EE88: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern char *sound_from_handle(int);
extern s32 point_light_add(const void *, f32, f32, f32, f32, f32);
extern void moby_delete_pal(void *);
extern void moby_update_bounds(void *);
extern f32 rand_range_pal(f32, f32);
extern void func_L01_00591BD8(void *, u8, s32);
extern void damage_record_init_pal(void *, s32, s32, vu0_q, f32);
extern void sound_stop_handle(s32);
extern s32 sound_play_class_on_moby_pal(s32, s32, s32, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 aim_marker_follow_trace(u8 *, u8 *);
extern void shot_update_target_point_ntsc(s32, void *);
extern void station_boss_shot_move(u8 *, u8 *);
extern void station_boss_shot_explode(u8 *, u8 *);
extern void station_boss_shot_draw(void *);
extern void station_boss_shot_trace_trail(u8 *);
extern void trail_update(void *, vu0_q, void *);

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    vu0_q f30;
    vu0_q f40;
} CollisionQuery;

extern u8 *D_L01_003660F8[];
extern CollContext D_L01_00242440;
extern u8 draw_camera_l01[4];
extern u8 D_L01_00222B9C[4];
s32 station_boss_shot_light = -1;

static __inline__ s32 func_L01_00511098_owner(s32 index)
{
    if (index >= 0) {
        u8 *player = D_L01_003660F8[index];
        index = player ? *(s32 *)(player + 0x2F14) : -1;
    } else {
        index = -1;
    }
    return index;
}

static __inline__ s32 func_L01_00511098_check(CollContext *context) {
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ void func_0050EE88_restore(u8 *obj)
{
    u8 *parent = *(u8 **)(obj + 0xB8);
    if (parent && *(s16 *)(parent + 0xBC) == 0x2510) {
        u8 *data = *(u8 **)(parent + 0xAC);
        if (data) {
            u8 *child = *(u8 **)(data + 0x618);
            if (child) {
                *(s32 *)(child + 0x98) = *(s32 *)(*(u8 **)(child + 0x24) + 0x10);
                moby_update_bounds(*(u8 **)(data + 0x618));
            }
        }
    }
}

/* Update of the boss's shot: moves and traces it, explodes it on an accepted hit or after 1200
   frames, keeps its sound playing and deletes it once its timer has run out. */
void station_boss_shot_update(u8 *moby)
{
    CollisionQuery query;
    vu0_q start;
    u8 *vars;
    u8 *parent;
    u8 state;

    do {
        start = *(vu0_q *)(moby + 0x10);
        vars = *(u8 **)(moby + 0xAC);
    } while (0);
    parent = *(u8 **)(moby + 0xB8);

    if (parent && *(s16 *)(parent + 0xBC) == 0x2510) {
        u8 *other = *(u8 **)(parent + 0xAC);
        if (other) {
            u8 *child = *(u8 **)(other + 0x618);
            if (child) {
                *(s32 *)(child + 0x98) = 0;
                moby_update_bounds(*(u8 **)(other + 0x618));
            }
        }
    }

    state = moby[0x20];
    switch (state) {
    case 1:
    case 2: {
        s32 active = 0;
        u8 *entry = (u8 *)sound_from_handle(*(s16 *)(vars + 0x24));
        vu0_q dir;
        vu0_q velocity;
        vu0_q norm, scale, scaled;
        s32 length;
        s32 hit;
        s32 count;
        u8 *ignore;
        vu0_q *position;
        vu0_q *origin;
        CollisionQuery *params;

        if (entry && moby == *(u8 **)(entry + 0x1C))
            active = entry[0x10] != 0;
        if (!active)
            *(s16 *)(vars + 0x24) = sound_play_class_on_moby_pal(1, 4, (s32)moby, 0x2510);

        count = ++*(s32 *)vars;
        if (count >= 1001) {
            station_boss_shot_explode(moby, vars);
            func_L01_00591BD8(moby, 3, -1);
            do {
                entry = (u8 *)sound_from_handle(*(s16 *)(vars + 0x24));
            } while (0);
            if (entry && moby == *(u8 **)(entry + 0x1C) && entry[0x10]) {
                sound_stop_handle(*(s16 *)(vars + 0x24));
                *(s16 *)(vars + 0x24) = -1;
            }
        }
        shot_update_target_point_ntsc((s32)moby, vars);
        station_boss_shot_move(moby, vars);

        do {
            velocity = *(vu0_q *)(vars + 0x40);
            __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(norm));
        } while (0);
        __asm__("vmove.xyzw %0, %2\n\tqmtc2.ni %3, %1"
                : "=j"(dir), "=j"(scale) : "j"(velocity), "r"(1.5f));
        __asm__("vmul.xyzw $vf2, %1, %1\n\t"
                "vadday.x ACC, $vf2, $vf2y\n\tvmaddz.x %0, %0, $vf2z"
                : "+j"(norm) : "j"(dir) : "vf2");
        __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2"
                : "=r"(length) : "j"(scale), "j"(norm));
        query.f30 = norm;
        if (length)
            __asm__("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q"
                    : "+j"(dir) : "j"(velocity));
        else
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(dir));
        params = &query;
        __asm__("qmfc2.ni %0, %1" : "=r"(scaled) : "j"(dir));
        damage_record_init_pal(params, (s32)moby, 0x80800, scaled, *(f32 *)(vars + 0x14));

        position = (vu0_q *)(moby + 0x10);
        origin = &start;
        ignore = *(u8 **)(moby + 0xB8);
        params = &query;
        query.f28 = *(s32 *)(vars + 4);
        player_mobys_restore_collision_except(func_L01_00511098_owner(*(s32 *)(vars + 8)));
        hit = coll_test_line(origin, position, 0x1000, ignore, params);

        if (hit) {
            if (func_L01_00511098_check(&D_L01_00242440)) {
                u8 *entry = D_L01_00242440.entry;
                if ((u8)(entry[0x20] ^ 3) == 0) {
                    func_L01_00591BD8(entry, 4, -1);
                }
            }
        }
        player_mobys_clear_collision();
        if (hit && aim_marker_follow_trace(moby, vars)) {
            station_boss_shot_explode(moby, vars);
            *(u8 **)(vars + 0x2C) = moby;
            func_L01_00591BD8(moby, 3, -1);
        }
        station_boss_shot_trace_trail(moby);
        if (station_boss_shot_light == -1) {
            f32 y = rand_range_pal(0.75f, 1.0f);
            f32 size = rand_range_pal(0.1f, 0.35f);
            station_boss_shot_light = point_light_add(moby + 0x10, 5.0f, 0.0f, y, 0.35f, size);
        }
        break;
    }
    case 3:
        if (timer_tick_pal((s32 *)vars)) {
            u8 *entry;
            func_0050EE88_restore(moby);
            entry = (u8 *)sound_from_handle(*(s16 *)(vars + 0x24));
            if (entry && moby == *(u8 **)(entry + 0x1C) && entry[0x10]) {
                sound_stop_handle(*(s16 *)(vars + 0x24));
                *(s16 *)(vars + 0x24) = -1;
            }
            moby_delete_pal(moby);
            return;
        }
        break;
    }
    trail_update(draw_camera_l01, *(vu0_q *)(moby + 0x10), vars + 0x450);
    func_0050EE88_restore(moby);
    callback_list_append_pal(D_L01_00222B9C, station_boss_shot_draw, moby);
}
