/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x11C];
    f32 originX;
    f32 originY;
    f32 offsetX;
    f32 offsetY;
    u8 pad12C[0x13C - 0x12C];
    f32 angle;
    f32 scale;
    u8 pad144[8];
    s32 flags;
    u8 pad150[0x20];
} Player;

extern Player map_views[];
extern u8 screen_mirror_enabled;

extern s32 gui_context_current(void);
extern f32 math_sin(f32);
extern f32 math_cos(f32);

/* Transform a point to the player's view, including the optional horizontal mirror. */
void map_world_to_screen(f32 *out, f32 x, f32 y) {
    s32 ctx = gui_context_current();
    f32 dx;
    f32 dy;
    f32 s;
    f32 c;

    dx = (x - map_views[ctx].originX) / map_views[ctx].scale;
    dy = (y - map_views[ctx].originY) / map_views[ctx].scale;
    s = math_sin(-map_views[ctx].angle);
    c = math_cos(-map_views[ctx].angle);
    out[0] = dx * c + dy * s;
    out[1] = (dy * c - dx * s) * -1.33333f;
    if (screen_mirror_enabled != 0) {
        out[0] = -out[0];
    }
    out[0] += map_views[ctx].offsetX;
    out[1] += map_views[ctx].offsetY;
}
