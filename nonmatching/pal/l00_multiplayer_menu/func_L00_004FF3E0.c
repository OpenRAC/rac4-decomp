/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft, 184 bytes versus 180 on disc. The saved registers, conditional move,
 * and call delay slots still differ.
 * Compare with: python tools/check_func.py --version pal func_L00_004FF3E0 nonmatching/pal/l00_multiplayer_menu/func_L00_004FF3E0.c --diff
 */
#include "common.h"

typedef struct {
    s32 command;
    u32 available;
    u32 offset;
    u8 *buffer;
} PalConnectionBuffer;

typedef struct {
    u8 pad00[0xB4];
    PalConnectionBuffer fB4;
} PalMenuConnectionState;

typedef struct {
    u8 pad00[0x54];
    PalMenuConnectionState *state;
} PalMenuConnection;

extern s32 func_L00_004FF300(PalMenuConnection *connection, void *buffer, s32 count);
extern void *func_0011A370(void *dest, const void *source, u32 size);

/* Copies from the pending reply while preserving the buffer cursor. */
s32 func_L00_004FF3E0(PalMenuConnection *connection, void *out, u32 count)
{
    PalConnectionBuffer *buffer = &connection->state->fB4;
    s32 copied = count;

    if (buffer->available == 0 || buffer->command != 0x17) {
        copied = func_L00_004FF300(connection, out, 1);
        if (copied <= 0) {
            return copied;
        }
        copied = count;
        buffer->available++;
        buffer->offset--;
    }
    if (buffer->available < (u32)copied) {
        copied = buffer->available;
    }
    func_0011A370(out, buffer->buffer + buffer->offset, copied);
    return copied;
}
