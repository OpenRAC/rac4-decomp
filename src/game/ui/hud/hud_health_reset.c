#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void hud_health_sample(void);
extern void hud_health_draw_bars(void);
extern void hud_health_build_ui(void);
extern s32 gui_context_current(void);
extern s32 hud_health_short[];

/* Builds the current player's health HUD, snaps the shown values to the real ones and restarts
   its fade-in. */
void hud_health_reset(void) {
    s32 player;
    void *hud;
    f32 temp_f0, temp_f1, temp_f2;
    u8 temp_v0;

    player = gui_context_current();
    hud = (void *)((u8 *)hud_health_short + (player * 0x50));

    hud_health_build_ui();
    hud_health_sample();

    // Load fields and perform conversions
    temp_f1 = *(f32 *)((u32)hud + 0xC);
    temp_v0 = *(u8 *)((u32)hud + 0x28);
    temp_f0 = *(f32 *)((u32)hud + 0x0);
    temp_f2 = *(f32 *)((u32)hud + 0x20);

    *(f32 *)((u32)hud + 0x10) = temp_f1;
    *(f32 *)((u32)hud + 0x4) = temp_f0;
    *(f32 *)((u32)hud + 0x2C) = (f32)temp_v0;
    *(f32 *)((u32)hud + 0x24) = temp_f2;

    hud_health_draw_bars();

    *(s32 *)((u32)hud + 0x44) = 0;
    *(s32 *)((u32)hud + 0x40) = 0;
}
