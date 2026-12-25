/* cflags: -Wa,-G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[8];
    s16 x80;
} Hud;

typedef struct {
    u8 on;
    u8 done;
} HudFlags;

extern Hud level_load_state;
extern HudFlags D_00222048;
extern void transition_scene_free_mobys(void);
extern s32 func_004F6080(void);
extern void func_004F63D0(void);
extern void screen_fade_update(s32, s32, s32, s32);

void func_004F7428(void) {
    if (D_00222048.on != 0) {
        transition_scene_free_mobys();
        if (func_004F6080() == 1) {
            func_004F63D0();
        }
        if (D_00222048.done == 0) {
            D_00222048.done = 1;
        }
    }
    screen_fade_update(level_load_state.x74, level_load_state.x80, 12, 12);
}
