/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 324 / disc 332. Dispatches each descriptor word to a method and stops on a terminal opcode or nonzero callback result. Call scheduling and return flow differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00553188.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00553188
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00553188.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 324 / disc 348. */
#include "common.h"

typedef struct PalRuntimeContext PalRuntimeContext;
typedef s32 (*PalRuntimeOp)(PalRuntimeContext *, s64, s64, s64, s64);
typedef s32 (*PalRuntimeNext)(PalRuntimeContext *, s32, u64 *, u32, s32, s32);

struct PalRuntimeContext {
    PalRuntimeOp *operations;
    u8 pad04[0x14];
    s32 count;
    const u64 *program;
    s32 cursor;
    u8 pad24[0x24];
    u64 registers[16];
    PalRuntimeNext next;
    s32 mode;
    u8 padD0[0x10];
    u64 flags;
};

s32 func_L00_00553188(PalRuntimeContext *context, s32 mode)
{
    const u64 *program;
    s32 callNext;

    context->cursor = 0;
    callNext = (s32)(context->flags & 2);
    program = context->program;
    if (callNext && context->next == NULL) {
        callNext = 0;
    }
    context->mode = mode;
    for (;;) {
        u64 instruction;
        s64 opcode;
        s32 result;

        if (context->cursor > context->count) {
            return 9;
        }
        if (callNext) {
            result = context->next(context, context->mode, context->registers, 0xFFFFFFFFU, 0, 0);
            if (result != 0) {
                return result;
            }
        }
        instruction = program[context->cursor++];
        if (instruction == 0) {
            return 0;
        }
        opcode = (s32)(instruction & 0xFF);
        result = context->operations[opcode >> 4](context, opcode & 0xF,
                                                 (s32)((instruction >> 8) & 0xFF),
                                                 (s32)((instruction >> 16) & 0xFF),
                                                 (s32)((instruction >> 24) & 0xFF));
        if (result != 0 || opcode == 1) {
            return result;
        }
    }
}
