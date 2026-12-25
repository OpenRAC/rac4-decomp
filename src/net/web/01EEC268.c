/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 func_01EEBEA4(s32, s32);

/* Sets the state of a stream. */
static inline s32 set_state(s32 stream, s32 state) {
    return func_01EEBEA4(stream, state);
}

/* Sets the stream to state 13. */
s32 func_01EEB9CC(s32 connection) {
    return set_state(connection, 0xD);
}

typedef struct Type1_01EEB9E8 Type1_01EEB9E8;
typedef struct {
    char _p0[0x3C];
    void (*f3C)(Type1_01EEB9E8 *);
    void (*f40)(Type1_01EEB9E8 *);
    char _p44[0xC];
    void (*f50)(Type1_01EEB9E8 *);
} Vt_01EEB9E8;
struct Type1_01EEB9E8 {
    Vt_01EEB9E8 *f0;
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
extern char D_0019B870[];
extern s32 web_get_error(void);
extern s32 func_01EEA9A8(Type1_01EEB9E8 *);
extern s32 func_01EEAB08(Type1_01EEB9E8 *);
extern void func_01EED528(s32 arg0);
extern void func_01EEAF24(Type1_01EEB9E8 *);
extern void func_01EF0C1C(void *a0);

/* Receives the response: handles the status code (following a 302 redirect), times out after
   3600 idle frames with error 2, and sets state 1 when finished. */
void func_01EEB9E8(Type1_01EEB9E8 *connection) {
    s32 finished;

    if (connection->f20 == 0) {
        assert_fail(D_0019B870, 0x4CF);
    }
    if (web_get_error() != 0) {
        return;
    }
    if (connection->f8698 != 0) {
        finished = func_01EEA9A8(connection);
    } else {
        finished = func_01EEAB08(connection);
    }
    if (finished != 0) {
        connection->f0->f3C(connection);
        if (connection->f869C != 200 && connection->f869C != 0x12E) {
            func_01EED528(9);
        }
        connection->f0->f40(connection);
        if (connection->f869C == 0x12E) {
            finished = 0;
            func_01EEAF24(connection);
        }
        func_01EF0C1C(&connection->f540);
    }
    if (connection->f86A0 > 0xE10) {
        func_01EED528(2);
        return;
    }
    connection->f86A0++;
    if (finished != 0) {
        connection->f0->f50(connection);
        func_01EEBEA4(connection, 1);
    }
}

/* Sets the stream to state 12. */
s32 func_01EEBC38(s32 connection) {
    return set_state(connection, 0xC);
}

typedef struct Socket {
    u8 pad0[8];
    struct {
        u8 pad0[0x24];
        s32 (*f24)(struct Socket *, s32, s32);
        u8 pad28[0x14];
        s32 (*f3C)(struct Socket *);
    } *f8;
} Socket;

typedef struct HttpConnection {
    struct {
        u8 pad0[0x4C];
        s32 (*f4C)(struct HttpConnection *);
    } *f0;
    u8 pad4[0x14];
    s32 f18;
    s32 f1C;
    Socket *f20;
    s32 f24;
} HttpConnection;

/* Opens the source of a stream and starts it, or sets the error that the step gave. The do while (0) keeps the last call
 * a call: written plainly it becomes a jump. */
void func_01EEBC70(HttpConnection *connection) {
    if (connection->f20->f8->f24(connection->f20, connection->f1C, connection->f24) == 0) {
        func_01EED528(15);
        return;
    }
    connection->f18 = 1;
    if (connection->f20->f8->f3C(connection->f20) == 0) {
        if (connection->f0->f4C(connection) == 0) {
            func_01EEBEA4(connection, 10);
            return;
        }
        func_01EEBEA4(connection, 7);
        return;
    } else {
        do {
            func_01EEBEA4(connection, 6);
        } while (0);
    }
}

/* Sets the stream to state 2. */
s32 func_01EEBDA0(s32 connection) {
    return set_state(connection, 2);
}

typedef struct Type1_01EEBDD4 Type1_01EEBDD4;
typedef struct { char _p0[0xC]; s32 (*fC)(Type1_01EEBDD4 *, void *, s32, s32 *); } Type2_01EEBDD4;
struct Type1_01EEBDD4 { char _p0[8]; Type2_01EEBDD4 *vt; };

/* Starts the host lookup of a stream: state 5 when it completes at once, 4 when it is pending,
   and an error when it fails. */
void func_01EEBDD4(u8 *connection) {
    s32 is_done = 0;
    Type1_01EEBDD4 *socket = *(Type1_01EEBDD4 **)(connection + 0x20);
    s32 r = socket->vt->fC(socket, connection + 0x658, *(s32 *)(connection + 0x138), &is_done);
    *(s32 *)(connection + 0x1C) = r;
    if (r == 0) {
        func_01EED528(0x12);
        return;
    }
    if (is_done != 0) {
        func_01EEBEA4(connection, 5);
    } else {
        func_01EEBEA4(connection, 4);
    }
}

extern s32 http_connection_get_state(void *arg0);
extern void func_01EEBB48(void *);
extern void func_01EEBD30(void *);
extern void func_01EEBDBC(void *);
extern void func_01EEBE54(void *);

/* Runs one step of a connection according to its state. Returns 1 only in state 2. */
s32 func_01EEC268(void **connection)
{
    s32 done;
    s32 state;

    done = 0;
    state = http_connection_get_state(connection);
    switch (state) {
    case 8:
        assert_fail(D_0019B870, 0x662);
        break;
    case 4:
        func_01EEBE54(connection);
        break;
    case 1:
        func_01EEBDA0((s32)connection);
        break;
    case 2:
        done = 1;
        func_01EEBDBC(connection);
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
    case 10:
        func_01EEBB48(connection);
        break;
    case 11:
        func_01EEBC38((s32)connection);
        break;
    case 12:
        func_01EEB9CC((s32)connection);
        break;
    case 13:
        func_01EEB9E8(connection);
        break;
    case 0:
        assert_fail(D_0019B870, 0x65C);
        break;
    case 7:
        assert_fail(D_0019B870, 0x65F);
        break;
    case 9:
        assert_fail(D_0019B870, 0x665);
        break;
    case 0x7FFFFFFF:
        assert_fail(D_0019B870, 0x668);
        break;
    default:
        assert_fail(D_0019B870, 0x66B);
        break;
    }
    return done;
}
