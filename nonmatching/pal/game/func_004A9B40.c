/* PAL SCES_532.85 near miss.
 * SIZE 192/172. The compiler emits comparisons and moves for the two clamps in place of max.s and min.s.
 * Reproduce: python3 tools/check_func.py --version pal func_004A9B40 nonmatching/pal/game/func_004A9B40.c --diff
 */
extern u8 D_00308208[];
extern s32 D_00221750;
extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *group, s32 index);
extern s32 func_005064A8(s32 handle, f32 amount);

typedef struct State {
    s32 kind;
    char pad[0x64];
    f32 timer;
} State;

/* Decay a positive timer and report its fraction of five, clamped to 0..1. */
void func_004A9B40(void) {
    State *state = (State *)(D_00308208 + func_00506BB8() * 0xB8);
    f32 value = state->timer;
    f32 unit;

    if (!(value > 0.0f)) {
        return;
    }
    if (state->kind != 2) {
        return;
    }
    value = value - 0.033000f;
    if (value < 0.0f) {
        value = 0.0f;
    }
    unit = value / 5.0f;
    if (unit > 1.0f) {
        unit = 1.0f;
    }
    state->timer = value;
    func_005064A8(func_004A2798(&D_00221750, 0x2F), unit);
}
