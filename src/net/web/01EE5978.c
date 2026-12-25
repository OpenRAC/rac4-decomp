/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 http_connection_get_state(void *arg0);
extern s32 func_01EEB9CC(s32 a0);
extern void func_01EEB9E8(void *);
extern void func_01EEBB48(void *);
extern s32 func_01EEBC38(s32 a0);
extern void func_01EEBC70(void *);
extern void func_01EEBD30(void *);
extern s32 func_01EEBDA0(s32 a0);
extern void func_01EEBDBC(void);
extern void func_01EEBDD4(void *);
extern void func_01EEBE54(void *);
extern void assert_fail(char *, s32);
extern u8 D_0019B160[];

/* Runs one step of a secure connection according to its state. Returns 1 only in state 2. */
s32 func_01EE5978(void **connection)
{
    s32 done;
    s32 state;

    done = 0;
    state = http_connection_get_state(connection);
    switch (state) {
    case 0:
        assert_fail((char *)D_0019B160, 0x278);
        break;
    case 0x7FFFFFFF:
        assert_fail((char *)D_0019B160, 0x27B);
        break;
    case 1:
        func_01EEBDA0((s32)connection);
        break;
    case 2:
        done = 1;
        ((void (*)(void *))func_01EEBDBC)(connection);
        break;
    case 3:
        func_01EEBDD4(connection);
        break;
    case 5:
        func_01EEBC70(connection);
        break;
    case 6:
        func_01EEBD30(connection);
        break;
    case 0xA:
        func_01EEBB48(connection);
        break;
    case 0xB:
        func_01EEBC38((s32)connection);
        break;
    case 0xC:
        func_01EEB9CC((s32)connection);
        break;
    case 0xD:
        func_01EEB9E8(connection);
        break;
    case 7:
        ((void (*)(void *))*(void **)((u8 *)*connection + 0x64))(connection);
        break;
    case 4:
        func_01EEBE54(connection);
        break;
    case 8:
        ((void (*)(void *))*(void **)((u8 *)*connection + 0x68))(connection);
        break;
    case 9:
        ((void (*)(void *))*(void **)((u8 *)*connection + 0x6C))(connection);
        break;
    }
    return done;
}
