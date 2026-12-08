/* cflags: @ee296 -Os -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 512 / disc 520.
 *
 * Best candidate: dec08w/p8.c, SIZE 512/520, @ee296 -Os -G0. Earlier p2 hit the retail extent
 * with 108 wrong words but used a mismatched allocator-block layout and passed a single struct
 * member where 00410468 writes 3 words. p8 models that storage as a union with a three-word
 * array, preserves the backward allocation branch, and uses the caller's nine-argument
 * interface. The 004102F8 width selector returns 2 through 6, so the table count and
 * allocation size are bounded.
 *
 * Retail keeps job status in s2, the cursor in s1, modulus in s6, and the incrementing odd
 * power in s5. p8 uses different saved registers for these lifetimes, omits the first table
 * loop's padding and schedules the inner entry and cleanup differently. Eight attempts
 * exhausted. Next work needs to reconcile the shared array lifecycle provider types and check
 * the frontbin and level_00 copies as well as main. The F930 call's nine arguments are read at
 * the corresponding offsets/registers in its PAL body.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_0040F728 nonmatching/pal/shared/func_0040F728.c --diff
 */
#include "common.h"
#include "menu_record_memory.h"

typedef struct { s32 cap, n; u64 *d; } S;
typedef union { S array; s32 words[3]; } Storage;
extern void func_00410468(s32 *);
extern void func_00410478(S *);
extern s32 func_00410830(S *, S *, S *);
extern s32 func_00410AF8(S *, S *, u64, S *);
extern s32 func_00413B10(s32);
extern s32 func_00410CF8(S *, S *, S *, u64, S *);
extern s32 func_0040F930(Storage *, s32, s32, s32, u64, S *, S *, S *, s32);
extern s32 func_004033B0(s32);

/* Prepare the temporary array used for modular exponentiation. */
s32 func_0040F728(S *input, s32 offsets, s32 offsetCount, s32 width, s32 limit, S *modulus, u64 factor, S *result, s32 ctx)
{
    Storage scratch;
    Storage *table, *slot;
    s32 count, i, power = 1, status;

    func_00410468(scratch.words);
    goto allocate;
prepare:
    if (count > 0) {
        i = count;
        slot = table;
        do {
            func_00410468((slot++)->words);
        } while (--i != 0);
    }
    status = func_00410830(input, modulus, &table->array);
    if (status != 0) goto out;
    if (limit != power) {
        status = func_00410AF8(&table->array, modulus, factor, &scratch.array);
        if (status != 0) goto out;
        status = func_00413B10(ctx);
        if (status != 0) goto out;
        i = 1;
        power = 3;
        slot = table + 1;
        do {
            Storage *previous;

            if (i++ >= count) break;
            if (limit < power) break;
            power += 2;
            previous = slot - 1;
            status = func_00410CF8(&previous->array, &scratch.array, modulus, factor, &(slot++)->array);
        } while (status == 0);
        if (status != 0) goto out;
    }
    status = func_0040F930(table, count, offsets, offsetCount, factor, &scratch.array, modulus, result, ctx);
    goto out;
allocate:
    count = (u32)power << (width - 1);
    table = (Storage *)func_004033B0((s32)((u32)count * sizeof(*table)));
    if (table != NULL) goto prepare;
    count = 0;
    status = 0x100;
out:
    if (table != NULL) {
        if (count > 0) {
            i = count;
            slot = table;
            do {
                func_00410478(&(slot++)->array);
            } while (--i != 0);
        }
        func_00403440(table);
    }
    func_00410478(&scratch.array);
    return status;
}
