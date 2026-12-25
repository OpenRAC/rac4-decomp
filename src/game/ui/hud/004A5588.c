#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    char _p0[0x40];
    s32 state;
    s32 changed;
    s32 f48;
    f32 fade;
} Type1;

extern s32 ui_value_approach_or_snap(f32 *value, f32 target);
extern void func_004A5688(void);
extern void func_004A5720(void);
extern void func_004A5978(void);
extern void func_004A5F08(void);
extern void func_005014B0(s32 a0);
extern s32 gui_context_current(void);
extern Type1 hud_health[];

/* Updates the health HUD for a frame: fades it in or out, reads the values, animates and draws;
   closes the screen once faded out. */
void func_004A5588(s32 screen) {
    Type1 *hud;

    hud = &hud_health[gui_context_current()];
    switch (hud->state) {
    case 1:
        break;
    case 0:
        if (!(u8)ui_value_approach_or_snap(&hud->fade, 1.0f)) {
            hud->state = 1;
        }
        func_004A5688();
        break;
    case 2:
        if (!(u8)ui_value_approach_or_snap(&hud->fade, 0.0f)) {
            func_005014B0(screen);
        }
        func_004A5688();
        break;
    }
    func_004A5720();
    if (hud->changed != 0) {
        func_004A5978();
    }
    func_004A5F08();
}
