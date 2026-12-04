/* Not matching yet. SIZE ours 164 / disc 160.
 * Reproduce with
 * python tools/check_func.py --version pal func_L05_004F4F00 nonmatching/pal/l05_dark_cathedral/func_L05_004F4F00.c --diff
 */
#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct Object Object;

typedef struct {
    u8 pad000[0x450];
    Object *f450;
    u8 pad454[0x18];
    s16 f46C;
} State;

struct Object {
    u8 pad00[0xAC];
    State *fAC;
};

extern void func_0046D258(Object *, s32, Quadword *);
extern void *func_00495C00(Quadword *, Quadword *, s32, s32, u32, u32, s32, f32, f32, f32);

void func_L05_004F4F00(Object *object)
{
    Quadword position;
    Quadword velocity;
    State *state = object->fAC;
    f32 amount = 1.0f - state->f46C / 100.0f;

    func_0046D258(state->f450, 0, &position);
    amount *= 210000.0f;
    velocity = 0;
    func_00495C00(&position, &velocity, 2, 0, 0x80204080, 0x80204080, 0, amount, amount, 0.0f);
}
