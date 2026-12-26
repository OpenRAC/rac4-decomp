/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_00516238 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


extern void *crypto_malloc(s32);
extern void *crypto_realloc(void *, s32, s32);
extern void crypto_free(void *);
extern void libc_memset(void *, s32, s32);

typedef struct ScriptVm {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 f18;
    /* 0x1C */ long *program;
    /* 0x20 */ s32 pad20;
    /* 0x24 */ s32 f24;
    /* 0x28 */ s32 label_count;
    /* 0x2C */ u8 pad2C[0x10];
    /* 0x3C */ void *f3C;
    /* 0x40 */ s32 *label_positions;
    /* 0x44 */ u8 pad44[0x8C];
    /* 0xD0 */ s32 fD0;
} ScriptVm;

/* Loads a program into a script VM: scans its instructions to record label positions and the
   highest slot index, then allocates the tables. Returns 0. */
s32 script_vm_load_program(void *vm_arg, void *program_arg) {
    ScriptVm *ctx = vm_arg;
    long *program = program_arg;
    s32 label_count = 0;
    s32 max_slot = 0;
    s32 i = 0;
    s32 capacity = ctx->label_count;
    s32 *labels;
    unsigned long instruction;
    s32 label;
    s32 slot;
    s32 j;

    if (capacity == 0) {
        labels = crypto_malloc(0x10);
        capacity = 4;
    } else {
        labels = ctx->label_positions;
        ctx->label_positions = 0;
    }
    libc_memset(labels, 0xFF, capacity * 4);
    ctx->fD0 = -1;
    ctx->f18 = 0;
    ctx->program = program;
    instruction = program[i++];
    ctx->f18++;
    while (instruction != 0) {
        label = -1;
        slot = -1;
        switch ((u32)(u8)instruction) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            slot = (instruction >> 16) & 0xFFFF;
            break;
        case 0x20:
            label = (instruction >> 16) & 0xFFFF;
            break;
        case 0x92:
            i++;
            break;
        }
        if (label >= 0) {
            if (capacity < label + 1) {
                labels = crypto_realloc(labels, (label + 5) * 4, capacity * 4);
                capacity = label + 4;
                ctx->label_count = capacity;
                for (j = label_count; j < capacity; j++) {
                    labels[j] = 0xFFFF;
                }
            }
            labels[label] = i;
            if (label_count < label + 1) {
                label_count = label + 1;
            }
        }
        if (max_slot < slot) {
            max_slot = slot;
        }
        instruction = program[i++];
        ctx->f18++;
    }
    ctx->label_count = label_count;
    if (ctx->label_positions != 0) {
        crypto_free(ctx->label_positions);
    }
    ctx->label_positions = labels;
    max_slot++;
    ctx->f24 = max_slot;
    if (max_slot > 0) {
        if (ctx->f3C != 0) {
            crypto_free(ctx->f3C);
        }
        ctx->f3C = crypto_malloc(max_slot * 4);
        libc_memset(ctx->f3C, 0, max_slot * 4);
    } else {
        ctx->f3C = 0;
    }
    return 0;
}
