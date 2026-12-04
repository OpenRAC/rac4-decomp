/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. BYTES 33/344. The two request paths and pending byte count are reconstructed. Result registers and branch delay slots still differ.
 * Compare with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_004FF1A8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004FF1A8.c --diff. */
#include "common.h"

typedef struct {
    u64 f00;
    s32 f08;
    u8 pad0C[0x108];
    s32 f114;
} PalMenuConnectionState;

typedef struct PalConnectionRequest PalConnectionRequest;

typedef struct {
    u8 pad00[0x10];
    PalConnectionRequest *f10;
    PalConnectionRequest *f14;
    s32 f18;
    u8 pad1C[0x38];
    PalMenuConnectionState *state;
} PalMenuConnection;

extern s32 *func_0011A1A0(void);
extern s32 func_L00_004FF4D8(PalMenuConnection *);
extern s32 func_L00_005054C0(PalMenuConnection *, s32, void *, s32);
extern s64 func_L00_00517148(PalConnectionRequest *, s32, s32, void *);
extern void func_L00_00501168(PalMenuConnection *);

s32 func_L00_004FF1A8(PalMenuConnection *connection, void *buffer, s32 length)
{
    s32 count;
    PalMenuConnectionState *state;

    *func_0011A1A0() = 0;
    state = connection->state;
    if (state->f114 != 0) {
        func_L00_004FF4D8(connection);
        state = connection->state;
    }
    if ((state->f00 & 4) != 0 && connection->f10 == connection->f14) {
        if (state->f08 == 0) {
            count = func_L00_005054C0(connection, 0x17, buffer, length);
            if (count <= 0) {
                return count;
            }
            (connection->state)->f08 = count;
        }
    finish:
        connection->f18 = 2;
        count = (s32)func_L00_00517148(connection->f10, 0xB, 0, NULL);
        if (count > 0) {
            connection->f18 = 1;
            func_L00_00501168(connection);
            (connection->state)->f00 &= ~4;
            state = connection->state;
            count = state->f08;
            state->f08 = 0;
        }
        return count;
    }
    count = func_L00_005054C0(connection, 0x17, buffer, length);
    if (count <= 0) {
        return count;
    }
    state = connection->state;
    if ((state->f00 & 4) != 0 && connection->f10 == connection->f14) {
        state->f08 = count;
        goto finish;
    }
    return count;
}
