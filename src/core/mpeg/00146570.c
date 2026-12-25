/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 mpeg_error();
extern s32 disable_interrupts(void);
extern s32 func_00142290(s32, s32 *);
extern s32 enable_interrupts(void);
extern char D_00195750[];
typedef struct { u8 pad[0x868]; void *mpeg; } Type1;
typedef struct { s32 type; s32 pad4; long f8; long f10; } Type2;

/* Reports a decoding error to the callback, resets the video decoder and stops its input DMA. */
void func_00146570(void *decoder) {
    Type1 *state = decoder;
    Type2 event;
    s32 interrupts_were_enabled;

    ((void (*)(void *, char *))mpeg_error)(state, D_00195750);
    event.type = 2;
    func_00142290((s32)state->mpeg, (s32 *)&event);
    *(volatile s32 *)0x10002010 = 0x40000000;
    event.type = 3;
    func_00142290((s32)state->mpeg, (s32 *)&event);
    interrupts_were_enabled = disable_interrupts();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B000 = 0;
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_enabled != 0) {
        enable_interrupts();
    }
    *(volatile s32 *)0x1000B020 = 0;
}
