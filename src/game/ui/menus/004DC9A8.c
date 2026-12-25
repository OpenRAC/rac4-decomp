#include "common.h"
#include "names/game.h"
typedef struct Obj {
    u8 pad[0xF8];
    s32 unkF8;
} Obj;
typedef struct State {
    u8 pad[0x15D];
    u8 unk15D;
    u8 pad15E[2];
    f32 unk160;
    u8 tail[4];
} State;
typedef struct Slot {
    u8 pad[8];
    Obj *obj;
    u8 tail[0x18];
} Slot;
extern State D_00322FC8[];
extern Slot D_00323130[];
extern s32 gui_context_current(void);
extern void func_0046E728(Obj *);
extern void moby_update_pose(Obj *);
extern void moby_update_bounds(Obj *);
/* Changes the model spin speed: 1 and 2 step it up or down within a limit, 3 stops it, 4 also
   marks a flag and resets the angle of all six models. */
void func_004DC9A8(s32 action)
{
    State *page = &D_00322FC8[gui_context_current()];
    f32 max_speed = 0.09817477f;
    f32 step = 0.024543693f;
    Obj *moby;
    s32 i;
    switch (action) {
    case 1:
        page->unk160 += step;
        if (max_speed < page->unk160)
            page->unk160 = max_speed;
        break;
    case 2:
        page->unk160 -= step;
        if (page->unk160 < -max_speed)
            page->unk160 = -max_speed;
        break;
    case 3:
        page->unk160 = 0.0f;
        break;
    case 4:
        page->unk15D = 1;
        page->unk160 = 0.0f;
        for (i = 0; i < 6; i++) {
            moby = D_00323130[i].obj;
            if (moby != 0) {
                moby->unkF8 = 0;
                func_0046E728(moby);
                moby_update_pose(moby);
                moby_update_bounds(moby);
            }
        }
        break;
    }
}
