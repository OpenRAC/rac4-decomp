#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

typedef struct {
    vu0_q pos;
    f32 scale;
    u8 pad14[0xC];
    Moby *target;
    u8 is_world_position;
    u8 view_index;
    u8 pad26[0xA];
    f32 screen_x;
    f32 screen_y;
    u8 pad38[8];
} ReticleMarker;

typedef struct {
    ReticleMarker e[14];
    s32 n;
} MarkerList;

typedef struct {
    u8 pad0[0x25CC];
    s32 state __attribute__((packed));
    u8 pad25D0[0x31F0 - 0x25D0];
} Player;

typedef struct {
    s32 width;
    s32 height;
    u8 pad8[8];
    s32 offset_x;
    s32 offset_y;
} Screen;

extern Player hero_list[];
extern MarkerList queued_target_markers;
extern Screen screen_info;
extern s32 split_screen_layout;

extern void hud_lock_on_marker_draw(s32);
extern vu0_q view_project_point(vu0_q);
extern void reticle_marker_draw(ReticleMarker *, f32, f32);

/* Makes a value a quarter smaller. */
static __inline__ void dim(f32 *shade) {
    f32 part = 0.75f;

    *shade = *shade * part;
}

/* A point of the screen from its two coordinates. */
static __inline__ vu0_q point_at(f32 x, f32 y) {
    return vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0));
}

/* Draws the view's queued target markers, then empties the queue. */
void target_markers_draw_queued(s32 view) {
    s32 i;
    ReticleMarker *marker;
    vu0_q screen;

    if (hero_list[view].state == 0x71) {
        queued_target_markers.n = 0;
        return;
    }

    hud_lock_on_marker_draw(view);
    if (queued_target_markers.n == 0) return;

    for (i = 0; i < queued_target_markers.n; i++) {
        marker = &queued_target_markers.e[i];
        if (marker->view_index != view || marker->target == 0 || marker->target->state == 0xFE || marker->target->state == 0xFD)
            continue;

        if (marker->is_world_position != 0) {
            screen = view_project_point(marker->pos);
            screen = point_at((vec_x(screen) - (f32)screen_info.offset_x) * 0.0625f,
                              (vec_y(screen) - (f32)screen_info.offset_y) * 0.0625f);
        } else {
            screen = point_at((f32)screen_info.width * marker->screen_x, (f32)screen_info.height * marker->screen_y);
        }

        if (split_screen_layout != 0) dim(&marker->scale);
        reticle_marker_draw(marker, vec_x(screen), vec_y(screen));
    }

    if (split_screen_layout == 0) queued_target_markers.n = 0;
}
