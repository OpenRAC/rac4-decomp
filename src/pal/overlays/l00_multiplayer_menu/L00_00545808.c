/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005094F8. */
#include "common.h"

typedef struct {
    s32 capacity;
    s32 length;
    u64 *limbs;
} TransformNumber;

typedef struct {
    u32 length;
    void *buffer;
    s32 f08;
    TransformNumber modulus;
    TransformNumber exponent;
} TransformState;

extern void func_L00_0054EC08(TransformNumber *);
extern void func_L00_005337F8(void *, s32, u32);
extern void func_L00_00533930(void *);

void func_L00_00545808(TransformState *state)
{
    func_L00_0054EC08(&state->modulus);
    func_L00_0054EC08(&state->exponent);
    if (state->buffer != NULL) {
        func_L00_005337F8(state->buffer, 0, state->length);
        func_L00_00533930(state->buffer);
    }
}
