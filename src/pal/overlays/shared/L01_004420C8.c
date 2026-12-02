#include "common.h"

extern void func_00470FD0(u8 *object);

/* Keep the saved object value unless the caller supplies a positive input. */
void func_L01_004420C8(u8 *object, f32 value)
{
    if (value > 0.0f) {
        value = (value * 1024.0f) * 1.5f;
    } else {
        value = *(f32 *)(object + 0xC);
    }
    func_00470FD0(object);
    *(f32 *)(object + 0xC) = value;
}
