#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 f20;
} Target;

typedef struct {
    vu0_q pos;
    f32 f10;
    u8 pad14[0xC];
    Target *f20;
    u8 f24;
    u8 f25;
    u8 pad26[0xA];
    f32 f30;
    f32 f34;
    u8 pad38[8];
} Marker;

typedef struct {
    Marker e[14];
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
extern MarkerList D_0022DC80;
extern Screen screen_info;
extern s32 split_screen_layout;

extern void func_L00_0059F1D8(s32);
extern vu0_q func_L00_005AB750(vu0_q);
extern void reticle_marker_draw(Marker *, f32, f32);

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
void func_L00_0059F8E8(s32 view) {
    s32 i;
    Marker *marker;
    vu0_q screen;

    if (hero_list[view].state == 0x71) {
        D_0022DC80.n = 0;
        return;
    }

    func_L00_0059F1D8(view);
    if (D_0022DC80.n == 0) return;

    for (i = 0; i < D_0022DC80.n; i++) {
        marker = &D_0022DC80.e[i];
        if (marker->f25 != view || marker->f20 == 0 || marker->f20->f20 == 0xFE || marker->f20->f20 == 0xFD)
            continue;

        if (marker->f24 != 0) {
            screen = func_L00_005AB750(marker->pos);
            screen = point_at((vec_x(screen) - (f32)screen_info.offset_x) * 0.0625f,
                              (vec_y(screen) - (f32)screen_info.offset_y) * 0.0625f);
        } else {
            screen = point_at((f32)screen_info.width * marker->f30, (f32)screen_info.height * marker->f34);
        }

        if (split_screen_layout != 0) dim(&marker->f10);
        reticle_marker_draw(marker, vec_x(screen), vec_y(screen));
    }

    if (split_screen_layout == 0) D_0022DC80.n = 0;
}
