/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
/* PAL SCES_532.85 near miss. SIZE 168/172.
 * The canonical interpolator matches its L05 copy. The float save slot,
 * conversion stall and call delay slots still differ.
 * Reproduce with
 * python tools/check_func.py --version pal func_L05_004F4440 nonmatching/pal/l05_dark_cathedral/func_L05_004F4440.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad000[0x454];
    f32 f454;
    f32 f458;
    f32 f45C;
    f32 f460;
    f32 f464;
    f32 f468;
    s16 f46C;
} State;

typedef struct {
    u8 pad00[0xAC];
    State *fAC;
} Object;

extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_L05_004F4370(Object *);

void func_L05_004F4440(Object *object)
{
    State *state = object->fAC;
    f32 fraction = 1.0f / (f32)state->f46C;
    f32 delta;

    delta = func_00454370(state->f458, state->f464);
    state->f464 = func_00454328(state->f464, delta * fraction);
    delta = func_00454370(state->f45C, state->f468);
    state->f468 = func_00454328(state->f468, delta * fraction);
    state->f460 = func_004756D0(state->f460, state->f454, fraction);
    func_L05_004F4370(object);
}
