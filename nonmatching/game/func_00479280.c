/* cflags: -mvu0-use-vf0-vf2 */
/* Not matching yet: SIZE ours 660 / disc 620. VU0 position update and history loop scheduling differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00479280 nonmatching/game/func_00479280.c --diff
 */
#include "vu0.h"

typedef struct {
    vu0_q pad0, position;
    u8 mode, pad21[2], life;
    u8 pad24[0x1C];
    u32 f40;
    f32 f44;
    u8 pad48[0xC];
    u8 f54, pad55[0x1F];
    u16 flags;
    u8 pad76[0x4A];
    vu0_q transform[3], fF0;
} Object;

typedef struct {
    vu0_q positions[8], vectors[8];
    u8 pad100[0x10];
    s32 delays[4];
    Object *copies[4];
    f32 factors[4];
    s16 head, length;
    Object *original;
    s32 count, active;
} History;

extern void func_004794F0(History *);
extern void func_004706F0(Object *);

/* Update the position history and age its dependent objects. */
void func_00479280(History *history, s32 ticks)
{
    Object *object;
    s32 i, empty;
    if (!history->active) {
        return;
    }
    object = history->original;
    if (!object || object->mode == 0xFE || object->mode == 0xFD) {
        func_004794F0(history);
        return;
    }
    history->positions[history->head] = object->position;
    history->vectors[history->head] = history->original->fF0;
    history->head = (history->head + 1) % 8;
    ++history->length;
    if (history->length >= 9) history->length = 8;

    for (i = 0; i < history->count; ++i) {
        s32 delay = history->delays[i];
        if (history->length >= delay) {
            Object *copy = history->copies[i];
            s32 offset = (history->head - delay + 8) % 8;
            vu0_q pos;
            f32 factor;
            copy->f40 = history->original->f40;
            copy->f54 = history->original->f54;
            copy->f44 = history->original->f44;
            pos = history->positions[offset];
            copy->position = pos;
            copy->fF0 = history->vectors[offset];
            factor = history->factors[i];
            if (factor != 0.0f) {
                union { f32 f; u32 bits; } scale;
                vu0_q delta, scaleVector;
                scale.f = factor;
                __asm__("vsub.xyz %0, %1, %2" : "=j"(delta) : "0"(pos), "j"(history->original->position));
                __asm__("qmtc2 %1, %0" : "=j"(scaleVector) : "r"(scale.bits));
                __asm__("vmulx.xyz %0, %1, %2x" : "=j"(delta) : "0"(delta), "j"(scaleVector));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(pos), "j"(delta));
                copy->position = pos;
            }
            func_004706F0(copy);
            object = history->original;
            if (object->flags & 0x8000) {
                copy->transform[0] = object->transform[0];
                copy->transform[1] = object->transform[1];
                copy->transform[2] = object->transform[2];
            }
        }
    }
    if (!ticks) {
        return;
    }
    empty = 1;
    for (i = 0; i < history->count; ++i) {
        Object *copy = history->copies[i];
        if (copy) {
            s32 life = copy->life;
            life -= ticks < life ? ticks : life;
            copy->life = life;
            if (copy->life) empty = 0;
        }
    }
    if (empty) func_004794F0(history);
}
