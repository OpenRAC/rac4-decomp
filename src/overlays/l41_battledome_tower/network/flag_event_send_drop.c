/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);
extern s32 collision_hit_material(void);
extern void guber_event_write(void *, void *, s32);
extern u8 *hero_list_full[];
extern vu0_q coll_hit_pushed_position_l41[];

static __inline__ vu0_q resized_open(vu0_q v, f32 length)
{
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

static __inline__ vu0_q joined(vu0_q xy, vu0_q zw)
{
    return pcpyld_asm(zw, xy);
}

/* Sends the flag's drop event. It steps from the flag against the carrier's facing, up to four
   further times while geometry is in the way, and writes the point reached into the event. */
void flag_event_send_drop(u8 *moby)
{
    u8 *ignored;
    void *event;
    u8 *hero;
    vu0_q pos;
    vu0_q step;
    vu0_q dir;
    vu0_q offset;
    s32 tries = 0;

    event = moby_guber_event_new(moby, 2, 0, 0xFA);
    pos = *(vu0_q *)(moby + 0x10);
    ignored = moby;
    dir = joined(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0));
    hero = NULL;
    if (*(s16 *)(*(u8 **)(ignored + 0xAC) + 0x10) >= 0) {
        hero = hero_list_full[*(s16 *)(*(u8 **)(ignored + 0xAC) + 0x10)];
        if (hero != NULL) {
            ignored = *(u8 **)(hero + 0x2EF0);
            dir = vu0_resize_copy(*(vu0_q *)(hero + 0x270), -1.0f);
        }
    }
    step = vu0_scale_xyz(dir, vu0_const_x(0x40066666));
    pos = vu0_add_apart_xyz(pos, step);
    if (hero != NULL) {
        offset = vu0_resize_copy(*(vu0_q *)(*(u8 **)(hero + 0x2EF0) + 0xD0), -0.4f);
        pos = vu0_add_apart_xyz(pos, offset);
    }
    while (coll_sphere_push(&pos, 2.0f, 0x24, (s32)ignored) && tries < 4) {
        tries++;
        if (hero == NULL || collision_hit_material() != 0xF) {
            pos = vu0_add_apart_xyz(pos, vu0_sub_xyz(coll_hit_pushed_position_l41[0], pos));
        } else {
            pos = *(vu0_q *)(hero + 0xA0);
            pos = vu0_add_apart_xyz(pos, resized_open(*(vu0_q *)(*(u8 **)(hero + 0x2EF0) + 0xD0), -0.4f));
            pos = vu0_add_apart_xyz(pos, step);
            break;
        }
    }
    pos = vu0_sub_xyz(pos, step);
    guber_event_write(event, &pos, 0x10);
}
