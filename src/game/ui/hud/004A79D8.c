#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[0x34];
    f32 f34;
    char p38[128];
} Type1;
extern Type1 quick_select[];
extern s32 gui_context_current(void);
extern s32 func_00498100(s32);
extern s32 func_00498120(s32);
extern s32 ui_value_approach_or_snap(f32 *, f32);
extern void func_004A83A8(void);

/* Interpolates the active record's state and calls its change handler. */
void func_004A79D8(void)
{
    s32 state = 0;
    s32 i = gui_context_current();
    Type1 *p = &quick_select[i];
    if (!func_00498100(i) || func_00498120(i) != 1)
        state = 1;
    if (ui_value_approach_or_snap(&p->f34, (f32)state))
        func_004A83A8();
}
