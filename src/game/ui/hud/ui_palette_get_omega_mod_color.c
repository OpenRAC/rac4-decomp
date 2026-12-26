#include "common.h"
#include "names/game.h"

extern s32 ui_palette_get_color(s32, s32);

// Map kind 1-8 to a pair of parameters (1: 3,1; 2: 0,0; 3: 0,3; 4: 10,2;
// 5: 5,0; 6: 4,0; 7: 2,1; 8: 6,0; any other kind 4,3) and return
// `ui_palette_get_color` of them.
s32 ui_palette_get_omega_mod_color(s32 kind) {
    s32 param_a, param_b;
    switch (kind - 1) {
    case 3: param_a = 10; param_b = 2; break;
    case 1: param_a = 0; param_b = 0; break;
    case 2: param_a = 0; param_b = 3; break;
    case 5: param_a = 4; param_b = 0; break;
    case 4: param_a = 5; param_b = 0; break;
    case 0: param_a = 3; param_b = 1; break;
    case 6: param_a = 2; param_b = 1; break;
    case 7: param_a = 6; param_b = 0; break;
    default: param_a = 4; param_b = 3; break;
    }
    return ui_palette_get_color(param_a, param_b);
}
