/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00516238. */
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x18];
    s32 instructionCount;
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

extern void *libc_memset(void *, s32, u32);

/* Loads a program into a script VM: scans its instructions to record label positions and the
   highest slot index, then allocates the tables. Returns 0. */
s32 script_vm_load_program(PalRuntimeProgram *context, const u64 *program)
{
    s32 used = 0;
    s32 largestOperand = 0;
    s32 index = 0;
    s32 capacity = context->targetCount;
    s32 *targets;
    u64 instruction;
    s32 target;
    s32 operand;
    s32 i;

    if (capacity == 0) {
        targets = func_L00_004FB1D8(16);
        capacity = 4;
    } else {
        targets = context->targets;
        context->targets = NULL;
    }

    libc_memset(targets, 0xFF, capacity * 4);
    context->current = -1;
    context->instructionCount = 0;
    context->program = program;
    instruction = program[index++];
    context->instructionCount++;
    while (instruction != 0) {
        target = -1;
        operand = -1;
        switch ((u32)(u8)instruction) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            operand = (instruction >> 16) & 0xFFFF;
            break;
        case 0x20:
            target = (instruction >> 16) & 0xFFFF;
            break;
        case 0x92:
            index++;
            break;
        }

        if (target >= 0) {
            if (capacity < target + 1) {
                targets = func_L00_004FB200(targets, (target + 5) * 4, capacity * 4);
                capacity = target + 4;
                context->targetCount = capacity;
                for (i = used; i < capacity; ++i) {
                    targets[i] = 0xFFFF;
                }
            }
            targets[target] = index;
            if (used < target + 1) {
                used = target + 1;
            }
        }
        if (largestOperand < operand) {
            largestOperand = operand;
        }

        instruction = program[index++];
        context->instructionCount++;
    }

    context->targetCount = used;
    if (context->targets != NULL) {
        crypto_free(context->targets);
    }
    context->targets = targets;
    largestOperand++;
    context->operandCount = largestOperand;
    if (largestOperand > 0) {
        if (context->operands != NULL) {
            crypto_free(context->operands);
        }
        context->operands = func_L00_004FB1D8(largestOperand * 4);
        libc_memset(context->operands, 0, largestOperand * 4);
    } else {
        context->operands = NULL;
    }
    return 0;
}
