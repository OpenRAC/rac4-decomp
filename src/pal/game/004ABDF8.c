#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad[0x158];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 pad3;
} Slot;

extern s32 map_selection_is_active(void);
extern void ui_state_set(void *, s32);
extern Slot map_views[];

void func_004ABDF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (map_selection_is_active() == 0) {
        map_views[arg0].a = arg1;
        map_views[arg0].b = arg2;
        map_views[arg0].c = arg3;
        map_views[arg0].d = arg4;
        map_views[arg0].e = arg5;
        ui_state_set(&map_views[arg0], 3);
    }
}
