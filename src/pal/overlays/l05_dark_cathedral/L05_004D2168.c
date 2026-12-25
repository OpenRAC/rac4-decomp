#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

struct Obj;

extern void func_L05_004D11C8(void *);
extern void moby_set_state(struct Obj *, u8, s32);
extern s32 func_L05_004D2458(u8 *moby, s32 index, vu0_q *start, vu0_q *end, f32 *scale);
extern void func_L05_004D2260(u8 *, vu0_q, vu0_q, f32);
/* L05 calls this empty hook with both endpoints and their scale. */
extern void func_L05_004D2CB0(u8 *, vu0_q, vu0_q, f32);
extern void cuboid_beams_draw(void *);

/* Initialise the object once, then process valid endpoint pairs and queue the draw callback. */
void func_L05_004D2168(u8 *moby)
{
    s32 state = moby[0x20];
    s32 i;
    vu0_q start;
    vu0_q end;
    f32 scale;

    switch (state) {
    case 0:
        func_L05_004D11C8(moby);
        moby_set_state((struct Obj *)moby, 1, -1);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            if (func_L05_004D2458(moby, i, &start, &end, &scale)) {
                func_L05_004D2260(moby, start, end, scale);
                func_L05_004D2CB0(moby, start, end, scale);
            }
        }
        callback_list_append(&D_00222B9C, cuboid_beams_draw, moby);
        break;
    case 2:
        break;
    }
}
