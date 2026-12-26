/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
    u8 pad28[0x1C];
    u16 flags;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20;
    u8 group_index;
    u8 pad22[2];
    MobyClass *class_;
    u8 pad28[6];
    s16 f2E;
    u8 f30;
    u8 pad31;
    s16 f32v;
    u16 flags;
    u8 pad36[2];
    s32 f38;
    u8 pad3C[0x34];
    f32 scale;
    u8 pad74[0x38];
    s32 pvars;
    u8 fB0;
    u8 padB1;
    s16 fB2;
    s16 fB4;
    s16 fB6;
    u8 padB8[0x38];
    f32 fF0;
    f32 pitch;
    f32 yaw;
    u8 padFC[4];
} Moby;

extern u8 D_001170D0[];
extern u8 D_00240000[];
extern Moby *moby_array[2];
extern s32 light_volumes[2];
s32 moby_static_spawned_count = 0;
s32 moby_static_instance_count = 0;

extern void moby_init(Moby *, s32, s32);
extern void moby_delete(Moby *);
extern void moby_pack_render_fields(Moby *, s32, s32, s32, s32);
extern void moby_update_bounds(Moby *);
extern void moby_find_light_volume(Moby *);
extern f32 collision_ground_height(vu0_q, s32, f32, f32, s32);
extern void vif0_send_chain_once(u8 *);

static __inline__ void set_point(f32 *to, f32 x, f32 y, f32 z) {
    to[0] = x;
    to[1] = y;
    to[2] = z;
    ((s32 *)to)[3] = 0;
}

/* Creates the level's mobys from their packed instance records, placing a second set after the
   existing ones, and writes each one's array index into the order table. */
void level_mobys_spawn(s32 *instances, s16 **index_map, s32 append) {
    s32 *in;
    s32 base;
    s32 start;
    s32 count;
    s32 i = 0;
    s32 k;

    vif0_send_chain_once(D_001170D0);
    in = instances;
    *index_map = (s16 *)D_00240000;
    base = append ? moby_static_spawned_count : 0;
    count = *in;
    in += 4;
    start = 0;
    if (append) {
        start = moby_static_instance_count;
    }
    for (k = 0; k < count; k++) {
        s32 *next = in + (*in >> 2);
        s32 bank;
        s32 group;
        s32 first;
        s32 last;
        s32 hidden;
        s32 drop;
        f32 height;
        Moby *moby;

        in++;
        bank = *in++;
        group = *in++;
        first = ((s16 *)in)[0];
        last = ((s16 *)in)[1];
        in++;
        hidden = *in == 0x7D0;
        (*index_map)[start + k] = i + base;
        moby = moby_array[0] + i + base;
        moby_init(moby, *in++, 1);
        moby->fB2 = group;
        moby->fB0 = bank;
        moby->fB4 = first;
        moby->fB6 = last;
        if (moby->class_ != NULL) {
            moby->scale = moby->class_->scale * *(f32 *)in;
        }
        in++;
        moby->f32v = *(u16 *)in;
        in++;
        moby->f30 = *(u8 *)in;
        in += 3;
        set_point((f32 *)&moby->position, ((f32 *)in)[0], ((f32 *)in)[1], ((f32 *)in)[2]);
        in += 3;
        moby->fF0 = ((f32 *)in)[0];
        moby->pitch = ((f32 *)in)[1];
        moby->yaw = ((f32 *)in)[2];
        in += 3;
        moby->group_index = *(u8 *)in;
        in++;
        drop = *in++;
        height = *(f32 *)in;
        in++;
        if (drop) {
            f32 ground = collision_ground_height(moby->position, 0, 0.5f, 32.0f, 0);

            if (ground > 0.0f) {
                moby->position = vu0_set_z(moby->position, vu0_float_x(ground + height));
            }
        }
        in++;
        moby->pvars = *in++;
        moby->f2E = 0x7F80;
        if (*in == 0) {
            moby->f2E = 0;
        }
        in++;
        if (moby->class_ != NULL) {
            moby->class_->flags |= *(u16 *)in;
        }
        moby->flags |= *(u16 *)in;
        in++;
        if (moby->class_ != NULL) {
            moby_update_bounds(moby);
        }
        if (light_volumes[0]) {
            moby_find_light_volume(moby);
        } else {
            s32 r = *in++;
            s32 g = *in++;
            s32 b = *in++;
            s32 tail = *in;

            moby_pack_render_fields(moby, (b << 16) + (g << 8) + r, 0, 0, 0);
            moby->f38 = tail;
        }
        if (hidden) {
            moby_delete(moby);
        }
        in = next;
        i++;
    }
}
