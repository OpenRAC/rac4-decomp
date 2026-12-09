/* cflags: -fno-opt-stack */
#include "common.h"

typedef struct {
    s32 count;
    s32 cursor;
    const f32 *values;
} Ring;

extern void func_0014A1D8(f32 *values, s32 count);
extern void func_0014A5E8(const Ring *ring, s32 position, s32 length, void *destination);
extern s32 func_0014D0E0(f32 quality);

/* Stores the length selected by quality, copies that window, and processes it. */
void func_0014B490(const Ring *ring, f32 *destination, s32 *length, s32 position, f32 quality)
{
    s32 count = func_0014D0E0(quality);

    *length = count;
    func_0014A5E8(ring, position, count, destination);
    func_0014A1D8(destination, *length);
}
