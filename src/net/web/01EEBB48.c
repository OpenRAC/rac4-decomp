/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(u8 *);
extern s32 func_01EEA354(void *, void *, void *, s32, s32, void *);
extern s32 func_01EEBEA4(s32, s32);
extern void func_01EED528(s32);
extern void assert_fail(const char *, s32);
extern u8 D_0019B870[];

/* Builds the request text, sends it over the connection's socket and moves to state 11; sets
   error 15 if the send fails. */
void func_01EEBB48(void *connection) {
    s32 sp0[4];
    u8 request[0x1C00];
    s32 sp1C10;
    s32 sp1C14;
    s32 length;
    void *temp_a0;

    length = func_01EEA354(connection, (u8 *)connection + 0x550, request, *(s32 *)((u8 *)connection + 0x654), 0x1C00, (u8 *)connection + 0x86A4);
    if (libc_strlen(request) >= 0x1C00U) {
        assert_fail(D_0019B870, 0x51B);
    }
    (*(void (**)(void *))((u8 *)*(void **)connection + 0x44))(connection);
    (*(void (**)(void *))((u8 *)*(void **)connection + 0x48))(connection);
    (*(void (**)(void *, u8 *, s32, s32 *, s32 *))((u8 *)*(void **)connection + 0x34))(connection, request, length, &sp1C10, &sp1C14);
    temp_a0 = *(void **)((u8 *)connection + 0x20);
    if ((*(s32 (**)(void *, s32, s32, s32 *))((u8 *)*(void **)((u8 *)temp_a0 + 8) + 0x2C))(temp_a0, sp1C10, sp1C14, sp0) == 0) {
        func_01EED528(0xF);
    }
    func_01EEBEA4((s32)connection, 0xB);
}
