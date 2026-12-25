#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x24];
    u8 f24;
    u8 pad25[3];
    f32 f28;
    u8 pad2C[4];
} UiPlate;

typedef struct {
    UiPlate e[10];
    u8 pad[0x20];
} Type2;

extern UiPlate D_003070A8[];
extern Type2 D_003072A8[];

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern s32 func_0049B650(s32 arg0);
extern s32 gui_context_current(void);
void func_0049DB18(s32 player, s32 index);

// Ease each slot's level toward its target and refresh the slots that changed.

/* Eases the fade of the current context's plate widget and redraws it when it changed. */
void func_0049D9D8(void) {
    s32 context;
    s32 i;
    UiPlate *plate;
    UiPlate *row;
    UiPlate *alt;
    s32 r;
    s32 changed;

    context = gui_context_current();
    alt = D_003070A8;
    row = D_003072A8[context].e;
    for (i = 0; i < 1; i++) {
        if (context == 4) {
            plate = (UiPlate *)((u32)i * sizeof(*alt) + (u32)alt);
        } else {
            plate = &row[i];
        }
        if (plate->f28 == 0.0f && plate->f24 == 0) {
            continue;
        }
        r = func_0049B650((s32)plate);
        changed = math_approach_fraction(&plate->f28, (f32)plate->f24, 0.0f, 0.04f) != 0.0f;
        if (changed | r) {
            func_0049DB18(context, i);
        }
    }
}
