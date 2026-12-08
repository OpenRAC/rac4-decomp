/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad00[0x128];
    s32 f128;
} NetState;

extern NetState *D_00167FB8;
extern s32 D_001B6AD0;
extern s32 func_01EA0668(u32 size);
extern void func_0011A518(void *dest, s32 value, s32 size);

/* Allocates and zeros the buffer and resets the associated state field. */
void func_01EC8E58(void)
{
    NetState *state;
    s32 *buffer = &D_001B6AD0;

    *buffer = func_01EA0668(0x400);
    state = D_00167FB8;
    if (state != NULL) {
        state->f128 = 0;
    }
    func_0011A518((void *)*buffer, 0, 0x400);
}
