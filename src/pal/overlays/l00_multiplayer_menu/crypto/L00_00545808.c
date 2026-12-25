/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005094F8. */
#include "common.h"
#include "names/pal/levels.h"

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
extern void mem_set_checked_mp_menu(void *, s32, u32);
extern void func_L00_00533930(void *);

void func_L00_00545808(TransformState *state)
{
    func_L00_0054EC08(&state->modulus);
    func_L00_0054EC08(&state->exponent);
    if (state->buffer != NULL) {
        mem_set_checked_mp_menu(state->buffer, 0, state->length);
        func_L00_00533930(state->buffer);
    }
}
