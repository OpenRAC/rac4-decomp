/* cflags: @ee296 -O2 -G0 -fno-regmove */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 836 / disc 848.
 *
 * Best structural near is p9.c, stock PAL SIZE ours 836 / disc 848. It uses EE-GCC 2.96, the direct-mode bottom-tested loop, and the ternary for the copy from incoming bytes to the destination. p2.c is closer by size at 844/848 but duplicates the direct loop preheader tests and moves more instructions. The default compiler changes the saved-register allocation. Whole-file -fmove-all-movables in p7 and p12 recovers the frame-pointer register save but materializes the 0x800 constant in two later locations rather than once in the initial direct-mode branch slot. Explicit condition labels, a separate direct-mode tail, disabled GCSE and a refreshed output-size local all changed the shape without resolving the shared tails or the loop scheduling. Twelve checks ran, including p10's rejected mixed declaration and its C89 correction in p11.
 *
 * The first retail mismatch in p9 is the prologue save at +0x38. The candidate does not retain the 0x800 limit in fp and reverses the direct loop's positive capacity test. The buffered-copy and output-compaction paths move the destination and pending count at different points. The converted path still schedules its output-block checks and callback-loop reloads differently. A source loop/condition shape that retains the capacity constant in the direct preheader and shares the later condition blocks would be needed before tuning the branch slots.
 *
 * The sole observed call site, 01ED09B0, supplies five arguments, uses the returned output length, and passes a writable output area. PAL 01ED3000 allocates 0xA1C bytes, confirming storage of 0x1E0 bytes at +0x3C and 0x800 bytes at +0x21C. The constructor sets fixed positive input and output block sizes together in conversion mode. It copies the block callback from the provider table into +0x28 and its private handle into +0x38. The callback receives handle, input block address and output block address. Its return is ignored, and the wrapper advances by the configured sizes. Provider initialization and the supported destinations' lifetime are still required evidence for adoption. PAL 0011A41C returns the destination and copies in either direction, so the three compaction calls use the overlap-safe helper. The source and destination for the ordinary 0011A370 copies must have the evidenced caller-provided extent and must not overlap. No direct global references exist in the body. The near was not submitted for relocation audit or landing.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01ED3320 nonmatching/pal/net/func_01ED3320.c --diff
 */
#include "common.h"

typedef void (*TransferBlock)(void *state, const u8 *input, u8 *output);

typedef struct {
    u8 pad00[8];
    s32 inputBlockSize;
    s32 outputBlockSize;
    u8 pad10[0x18];
    TransferBlock convert;
    u8 pad2C[4];
    s32 inputPending;
    s32 outputPending;
    void *state;
    u8 output[0x1E0];
    u8 input[0x800];
} BufferedTransfer;

extern void *func_0011A370(void *to, const void *from, u32 count);
extern void *func_0011A41C(void *to, const void *from, u32 count);

s32 func_01ED3320(BufferedTransfer *transfer, const u8 *src, s32 inputCount,
                 u8 *dst, s32 capacity)
{
    s32 produced = 0;
    s32 count;
    if (transfer->inputBlockSize == 0) {
        const s32 inputLimit = sizeof(transfer->input);
        goto direct_condition;
        do {
            if (capacity > 0) {
                count = transfer->inputPending;
                if (count > 0) {
                    u8 *buffer = transfer->input;
                    if (capacity < count)
                        count = capacity;
                    func_0011A370(dst, buffer, count);
                    dst += count;
                    transfer->inputPending -= count;
                    capacity -= count;
                    produced += count;
                    if (transfer->inputPending > 0)
                        func_0011A41C(buffer, transfer->input + count, transfer->inputPending);
                } else {
                    const u8 *current;
                    if (inputCount <= 0)
                        return produced;
                    count = capacity < inputCount ? capacity : inputCount;
                    current = src;
                    src += count;
                    produced += count;
                    func_0011A370(dst, current, count);
                    dst += count;
                    capacity -= count;
                    inputCount -= count;
                }
            } else {
                s32 pending = transfer->inputPending;
                count = inputLimit - pending;
                if (inputCount < count)
                    count = inputCount;
                if (count > 0) {
                    func_0011A370(transfer->input + pending, src, count);
                    transfer->inputPending += count;
                }
                return produced;
            }

direct_condition:
            ;
        } while (inputCount > 0 || capacity > 0);
        return produced;
    }

    if (capacity > 0x1E0)
        capacity = 0x1E0;
    if (inputCount <= 0 && capacity < transfer->outputBlockSize)
        return produced;
    do {
        s32 pending;
        if (inputCount > 0 && (pending = transfer->inputPending) < 0x800) {
            const u8 *current = src;
            count = 0x800 - pending;
            if (inputCount < count)
                count = inputCount;
            src += count;
            func_0011A370(transfer->input + pending, current, count);
            inputCount -= count;
            transfer->inputPending += count;
        } else if (capacity >= transfer->outputBlockSize &&
                   capacity < transfer->outputPending + transfer->outputBlockSize) {
            u8 *buffer = transfer->output;
            count = transfer->outputPending;
            if (capacity < count) {
                s32 blockSize = transfer->outputBlockSize;
                do {
                    count -= blockSize;
                } while (capacity < count);
            }
            func_0011A370(dst, buffer, count);
            dst += count;
            capacity -= count;
            transfer->outputPending -= count;
            produced += count;
            if (transfer->outputPending > 0)
                func_0011A41C(buffer, buffer + count, transfer->outputPending);
        } else {
            s32 consumed = 0;
            if (transfer->inputPending >= transfer->inputBlockSize &&
                transfer->outputPending + transfer->outputBlockSize <= 0x1E0) {
                do {
                    transfer->convert(transfer->state, transfer->input + consumed,
                                      transfer->output + transfer->outputPending);
                    consumed += transfer->inputBlockSize;
                    transfer->outputPending += transfer->outputBlockSize;
                } while (transfer->inputPending - consumed >= transfer->inputBlockSize &&
                         transfer->outputPending + transfer->outputBlockSize <= 0x1E0);
            }
            if (consumed <= 0)
                return produced;
            transfer->inputPending -= consumed;
            if (transfer->inputPending > 0)
                func_0011A41C(transfer->input, transfer->input + consumed, transfer->inputPending);
        }
    } while (inputCount > 0 || capacity >= transfer->outputBlockSize);
    return produced;
}
