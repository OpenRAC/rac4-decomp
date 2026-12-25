/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 kind;
    s32 f4, f8;
    void *id;
} Buffer;

typedef struct {
    s32 index;
    u32 mode;
    s32 ready;
    u8 padC[0x70];
    void *id;
    u8 pad80[0x14];
    Buffer *send;
    Buffer *receive;
    u8 pad9C[0x24];
} Stream;

extern u32 D_00169544;
extern Stream **D_00169548;
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EA9550(void *, u64);
extern s32 func_01EA95C0(void *);
extern void *func_01EC3430(void);
extern Buffer *func_01EC4D48(s32, u32, u32);
extern s32 func_01EC72E0(u32);

/* Opens a stream of the given mode in the first free slot of the table, which grows by ten when it is full, and gives
 * its slot back in *out. */
s32 func_01EC4E30(void **out, u32 mode, u32 sendSize, u32 receiveSize) {
    Stream **grown = NULL;
    Stream *stream;
    u32 slot = 0;
    u32 count;
    s32 error;

    if (mode >= 2) {
        return 2;
    }
    if (sendSize == 0) {
        return 2;
    }
    if (receiveSize == 0) {
        return 2;
    }

    if (D_00169544 != 0) {
        for (; slot < D_00169544; slot++) {
            if (D_00169548[slot] == NULL) {
                break;
            }
        }
    } else {
        /* FAKEMATCH: slot is 0 already and the store leaves no code. With this arm GCC counts the jump over the loop as
         * the less likely way and keeps both tests of the table's size, as on the disc. */
        slot = 0;
    }
    if (slot == D_00169544) {
        count = slot + 10;
        grown = NULL;
        error = func_01EA9550(&grown, count * 4);
        if (error) {
            return error;
        }
        if (D_00169548) {
            func_0011A370(grown, D_00169548, D_00169544 * 4);
            func_01EA95C0(&D_00169548);
        }
        D_00169544 = count;
        D_00169548 = grown;
    }
    error = func_01EA9550(&stream, sizeof(Stream));
    if (error) {
        return error;
    }
    D_00169548[slot] = stream;
    stream->index = slot;
    stream->mode = mode;
    stream->id = func_01EC3430();
    stream->ready = 0;
    if (mode == 1) {
        sendSize /= 2;
        receiveSize /= 2;
    }
    if (sendSize < 0x248) sendSize = 0x248;
    if (receiveSize < 0x248) receiveSize = 0x248;
    if (mode < 2) {
        Buffer *buffer = func_01EC4D48(slot, sendSize, receiveSize);
        if (buffer == NULL) {
            return 0x64;
        }
        stream->send = buffer;
        buffer->kind = 0;
        buffer->id = stream->id;
    }
    if (mode == 1) {
        Buffer *buffer = func_01EC4D48(slot, sendSize, receiveSize);
        if (buffer == NULL) {
            return 0x64;
        }
        stream->receive = buffer;
        buffer->kind = mode;
        buffer->id = stream->id;
    }
    error = func_01EC72E0(sendSize);
    if (error) {
        return error;
    }
    error = func_01EC72E0(receiveSize);
    if (error) {
        return error;
    }
    stream->ready = 1;
    *out = (void *)slot;
    return 0;
}
