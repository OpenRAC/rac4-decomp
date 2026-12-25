/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct Type1 Type1;
typedef struct {
    char _p0[0x3C];
    void (*f3C)(Type1 *);
    void (*f40)(Type1 *);
    char _p44[0xC];
    void (*f50)(Type1 *);
} Vt;
struct Type1 {
    Vt *f0;
    char _p4[0x1C];
    void *f20;
    char _p24[0x51C];
    s32 f540;
    char _p544[0x8154];
    s32 f8698;
    s32 f869C;
    s32 f86A0;
};

extern void assert_fail(char *, s32);
extern char D_0019B8F0[];
extern s32 web_get_error(void);
extern s32 func_01EEA9A8(Type1 *);
extern s32 func_01EEAB08(Type1 *);
extern void func_01EED528(s32 arg0);
extern void func_01EEAF24(Type1 *);
extern void func_01EF0C1C(void *a0);
extern void func_01EEBEA4__pal(Type1 *, s32);

/* Receives the response: handles the status code (following a 302 redirect), times out after
   3600 idle frames with error 2, and sets state 1 when finished. */
void func_01EEB9E8__pal(Type1 *connection) {
    s32 r;

    if (connection->f20 == 0) {
        assert_fail(D_0019B8F0, 0x4CF);
    }
    if (web_get_error() != 0) {
        return;
    }
    if (connection->f8698 != 0) {
        r = func_01EEA9A8(connection);
    } else {
        r = func_01EEAB08(connection);
    }
    if (r != 0) {
        connection->f0->f3C(connection);
        if (connection->f869C != 200 && connection->f869C != 0x12E) {
            func_01EED528(9);
        }
        connection->f0->f40(connection);
        if (connection->f869C == 0x12E) {
            r = 0;
            func_01EEAF24(connection);
        }
        func_01EF0C1C(&connection->f540);
    }
    if (connection->f86A0 > 0xE10) {
        func_01EED528(2);
        return;
    }
    connection->f86A0++;
    if (r != 0) {
        connection->f0->f50(connection);
        func_01EEBEA4__pal(connection, 1);
    }
}
