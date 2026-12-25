/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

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
extern s32 ssl3_check_renegotiation(PalMenuConnection *);
extern s32 ssl3_write_bytes(PalMenuConnection *, s32, void *, s32);
extern s64 func_L00_00517148(PalConnectionRequest *, s32, s32, void *);
extern void func_L00_00501168(PalMenuConnection *);

/* Writes application data as SSLv3 records, flushing the handshake write buffer when one is
   still in front. Returns the byte count or the I/O result. */
s32 ssl3_write(PalMenuConnection *ssl, void *buffer, s32 len)
{
    s32 count;
    s32 result;
    PalMenuConnectionState *state;

    *func_0011A1A0() = 0;
    state = ssl->state;
    if (state->f114 != 0) {
        ssl3_check_renegotiation(ssl);
        state = ssl->state;
    }
    if ((state->f00 & 4) != 0 && ssl->f10 == ssl->f14) {
        if (state->f08 == 0) {
            count = ssl3_write_bytes(ssl, 0x17, buffer, len);
            if (count <= 0) {
                return count;
            }
            (ssl->state)->f08 = count;
        }
    finish:
        ssl->f18 = 2;
        result = (s32)func_L00_00517148(ssl->f10, 0xB, 0, NULL);
        if (result <= 0) {
            return result;
        }
        {
            ssl->f18 = 1;
            func_L00_00501168(ssl);
            (ssl->state)->f00 &= ~4;
            count = ssl->state->f08;
            ssl->state->f08 = 0;
        }
        return count;
    }
    count = ssl3_write_bytes(ssl, 0x17, buffer, len);
    if (count <= 0) {
        return count;
    }
    state = ssl->state;
    if ((state->f00 & 4) != 0 && ssl->f10 == ssl->f14) {
        state->f08 = count;
        goto finish;
    }
    return count;
}
