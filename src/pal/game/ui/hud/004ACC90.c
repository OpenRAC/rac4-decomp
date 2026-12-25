/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} State;

typedef struct {
    u8 pad0[0x13C];
    f32 angle;
    f32 scale;
    u8 pad144[8];
    s32 flags;
    u8 pad150[0x20];
} Player;

extern State D_00308C60;
extern Player map_views[];
extern u8 D_0021DEB9;

extern s32 gui_context_current(void);
extern void func_004AAA58(f32 *out, f32 x, f32 y);
extern s32 func_005052D0(s32 handle, f32 a, f32 b);
extern s32 func_00506978(s32 handle, f32 a, f32 b);
extern s32 func_00504B90(u32 id, f32 amount);

/* Places widget 0x70008 at the converted position of D_00308C60, scales it by D_00308C60's size over the
 * player's scale (mirrored when D_0021DEB9 is set), turns it by the player's angle and sets flag 8. */
void func_004ACC90(void) {
    s32 ctx = gui_context_current();
    State *st = &D_00308C60;
    f32 pos[2];
    f32 angle;
    f32 sx;
    f32 sy;

    func_004AAA58(pos, st->x, st->y);
    func_005052D0(0x70008, pos[0], pos[1]);
    angle = map_views[ctx].angle;
    sy = st->height / map_views[ctx].scale * 1.33333f;
    sx = st->width / map_views[ctx].scale;
    if (D_0021DEB9 != 0) {
        sx = -sx;
        angle = -angle;
    }
    func_00506978(0x70008, sx, sy);
    func_00504B90(0x70008, angle);
    map_views[ctx].flags |= 8;
}
