/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef void (*TransferBlock_u)(void *state, const u8 *input, u8 *output);
typedef struct {
    u8 pad00[8];
    s32 inputBlockSize;
    s32 outputBlockSize;
    u8 pad10[0x18];
    TransferBlock_u convert;
    u8 pad2C[4];
    s32 inputPending;
    s32 outputPending;
    void *state;
    u8 output[0x1E0];
    u8 input[0x800];
} BufferedTransfer_u;
extern void *func_0011A370(void *to, const void *from, u32 count);
extern void *func_0011A41C(void *to, const void *from, u32 count);

s32 func_01ED3320(BufferedTransfer_u *transfer, const u8 *src, s32 inputCount, u8 *dst, s32 capacity) {
    s32 produced = 0;
    s32 count;
    if (transfer->inputBlockSize == 0) {
        const s32 inputLimit = sizeof(transfer->input);
        while (inputCount > 0 || capacity > 0) {
            if (capacity <= 0) {
                s32 pending = transfer->inputPending;
                count = inputLimit - pending;
                if (inputCount < count)
                    count = inputCount;
                if (count > 0) {
                    func_0011A370(transfer->input + pending, src, count);
                    transfer->inputPending += count;
                }
                break;
            }
            if (transfer->inputPending > 0) {
                u8 *buffer = transfer->input;
                count = transfer->inputPending;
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
                if (inputCount <= 0)
                    break;
                count = capacity < inputCount ? capacity : inputCount;
                func_0011A370(dst, src, count);
                src += count;
                dst += count;
                capacity -= count;
                inputCount -= count;
                produced += count;
            }
        }
        return produced;
    }

    if (capacity > 0x1E0)
        capacity = 0x1E0;
    while (inputCount > 0 || capacity >= transfer->outputBlockSize) {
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
            count = transfer->outputPending;
            while (capacity < count)
                count -= transfer->outputBlockSize;
            func_0011A370(dst, transfer->output, count);
            dst += count;
            capacity -= count;
            transfer->outputPending -= count;
            produced += count;
            if (transfer->outputPending > 0)
                func_0011A41C(transfer->output, transfer->output + count, transfer->outputPending);
        } else {
            s32 consumed = 0;
            while (transfer->inputPending - consumed >= transfer->inputBlockSize &&
                   transfer->outputPending + transfer->outputBlockSize <= 0x1E0) {
                transfer->convert(transfer->state, transfer->input + consumed,
                                  transfer->output + transfer->outputPending);
                transfer->outputPending += transfer->outputBlockSize;
                consumed += transfer->inputBlockSize;
            }
            if (consumed <= 0)
                return produced;
            transfer->inputPending -= consumed;
            if (transfer->inputPending > 0)
                func_0011A41C(transfer->input, transfer->input + consumed, transfer->inputPending);
        }
    }
    return produced;
}
