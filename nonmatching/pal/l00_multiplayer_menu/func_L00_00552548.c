/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 624 / disc 608. Builds the target index and allocates operand storage for the descriptor program. Register allocation and the table-growth loop differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00552548.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00552548
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00552548.c --diff. */
#include "pal/l00_hash_table.h"

typedef struct {
    u8 pad00[0x18];
    s32 count;
    const u64 *program;
    u8 pad20[4];
    s32 operandCount;
    s32 targetCount;
    u8 pad2C[0x10];
    s32 *operands;
    s32 *targets;
    u8 pad44[0x8C];
    s32 current;
} PalRuntimeProgram;

extern void *func_0011A518(void *, s32, u32);

s32 func_L00_00552548(PalRuntimeProgram *context, const u64 *program)
{
    s32 capacity = context->targetCount;
    s32 used = 0;
    s32 largestOperand = 0;
    s32 index = 0;
    s32 *targets;
    u64 instruction;

    if (capacity == 0) {
        capacity = 4;
        targets = func_L00_004FB1D8(4 * sizeof(*targets));
    } else {
        targets = context->targets;
        context->targets = NULL;
    }
    func_0011A518(targets, 0xFF, capacity * sizeof(*targets));
    context->current = -1;
    context->count = 0;
    context->program = program;
    instruction = program[index++];
    context->count = 1;

    while (instruction != 0) {
        u32 opcode = instruction & 0xFF;
        s32 target = -1;
        s32 operand = -1;

        switch (opcode) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            operand = (s32)((instruction >> 16) & 0xFFFF);
            break;
        case 0x20:
            target = (s32)((instruction >> 16) & 0xFFFF);
            break;
        case 0x92:
            index++;
            break;
        }
        if (target >= 0) {
            s32 next = target + 1;
            if (capacity < next) {
                s32 i;
                targets = func_L00_004FB200(targets, (target + 5) * sizeof(*targets), capacity * sizeof(*targets));
                capacity = target + 4;
                context->targetCount = capacity;
                for (i = used; i < capacity; i++) {
                    targets[i] = 0xFFFF;
                }
            }
            targets[target] = index;
            if (used < next) {
                used = next;
            }
        }
        if (largestOperand < operand) {
            largestOperand = operand;
        }
        instruction = program[index++];
        context->count++;
    }
    context->targetCount = used;
    if (context->targets != NULL) {
        func_L00_004FB228(context->targets);
    }
    context->targets = targets;
    context->operandCount = ++largestOperand;
    if (largestOperand > 0) {
        u32 size = largestOperand * sizeof(*context->operands);
        if (context->operands != NULL) {
            func_L00_004FB228(context->operands);
        }
        context->operands = func_L00_004FB1D8(size);
        func_0011A518(context->operands, 0, size);
    } else {
        context->operands = NULL;
    }
    return 0;
}
