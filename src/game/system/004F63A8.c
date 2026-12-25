#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[8];
    s16 f80;
} Type1;

extern u8 D_00221F48[2];
extern Type1 level_load_state[];
extern void transition_scene_free_mobys(void);
extern s32 func_004F5000(void);
extern void func_004F5350(void);
extern void screen_fade_update(s32, s32, s32, s32);

/* Refresh the enabled display path and apply the current dimensions. */
void func_004F63A8(void)
{
    if (D_00221F48[0]) {
        s32 enabled = 1;

        transition_scene_free_mobys();
        if (func_004F5000() == enabled)
            func_004F5350();
        if (!D_00221F48[1])
            D_00221F48[1] = enabled;
    }

    screen_fade_update(level_load_state->f74, level_load_state->f80, 15, 15);
}
