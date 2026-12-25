/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"


extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_0011A5D0(u8 *, u8 *);
extern void libc_strcpy(void *, void *);
extern s32 libc_strlen(u8 *);
extern void assert_fail(const char *, s32);
extern u8 D_0019B460[];
extern u8 D_0019B540[];
extern s64 D_0019B558[];
extern u8 D_0019B570[];
extern u8 D_0019B578[];
extern u8 D_0019B5C8[];
extern u8 D_0019B608[];
extern u8 D_0019B658[];
extern u8 D_0019B678[];

/* Builds an HTML page reporting status `arg1` from a template and fixed strings, writes it to
   `out` and returns its length. */
s32 func_01EE7904(s32 arg0, s32 status, u8 *out, s32 length) {
    u8 line[0x80];
    s64 html[0x40];

    ((void (*)(s8 *, s8 *, ...))libc_sprintf)((s8 *)line, (s8 *)D_0019B540, status);
    __builtin_memcpy(html, D_0019B558, 22);
    func_0011A5D0((u8 *)html, D_0019B570);
    func_0011A5D0((u8 *)html, D_0019B578);
    func_0011A5D0((u8 *)html, D_0019B5C8);
    func_0011A5D0((u8 *)html, line);
    func_0011A5D0((u8 *)html, D_0019B608);
    func_0011A5D0((u8 *)html, D_0019B5C8);
    func_0011A5D0((u8 *)html, D_0019B658);
    func_0011A5D0((u8 *)html, D_0019B678);
    if ((u32)libc_strlen((u8 *)html) >= 0x200U) {
        assert_fail(D_0019B460, 0x5BA);
    }
    libc_strcpy(out, html);
    return libc_strlen(out);
}

typedef struct {
    u8 pad000[0x264];
    void *f264;
} Message;

typedef struct {
    Message items[2];
    s32 count;
    s8 used[4];
} Queue;

typedef struct HttpConnection HttpConnection;

typedef struct {
    u8 pad00[0x18];
    void (*f18)(HttpConnection *, s32);
} ReplyMethods;

struct HttpConnection {
    ReplyMethods *methods;
};

typedef struct WebPage WebPage;
typedef void (*Handler)(s32, s32, s32, WebPage *, s32);

struct WebPage {
    u8 pad0000[0x3538];
    Queue queue;
    u8 pad3A10[0x3A3C - 0x3A10];
    s32 f3A3C;
    u32 f3A40;
    u8 pad3A44[0x5B10 - 0x3A44];
    s32 f5B10;
    u8 pad5B14[0x5B20 - 0x5B14];
    HttpConnection *f5B20;
    u8 f5B24[0x6360 - 0x5B24];
    Handler f6360;
    Handler f6364;
    s32 f6368;
    Handler f636C;
};


extern void libc_memset(void *, s32, s32);
extern void func_01EE955C(WebPage *, s32);
extern void func_01EED528(s32);
extern void func_01F075F4(void *);
extern void func_01F0760C(void *, s32);
extern void func_01F0C4EC(void *);
extern s32 http_memory_sink_get_result(void *, s32 *, s32 *);
extern s32 func_01F0C834(void *);
extern s32 func_01F0C83C(void *);

/* Copies a message; the target keeps its own method table. */
static __inline__ void assign(Message *to, const Message *from) {
    struct { void *p; void *q; } saved;

    saved.p = to->f264;
    *to = *from;
    to->f264 = saved.p;
}

/* Takes the first message that waits in the queue. */
static __inline__ void take_message(Queue *queue, Message *message) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (queue->used[i]) {
            s32 *count;

            assign(message, &queue->items[i]);
            libc_memset(&queue->items[i], 0, sizeof(Message));
            queue->used[i] = 0;
            count = &queue->count;
            (*count)--;
            break;
        }
    }
}

/* Fetches the answer to the running request and hands it to the handler for its status; returns
   the status, or 0 if there is no answer. */
s32 func_01EE8D18(WebPage *session, s32 *data, s32 *length) {
    u32 status;

    if (!http_memory_sink_get_result(session->f5B24, data, length)) {
        func_01EED528(0x1D);
        return 0;
    }
    session->f3A3C = func_01F0C834(session->f5B24);
    status = session->f3A40 = func_01F0C83C(session->f5B24);
    switch (status) {
    case 0:
        break;
    case 3: {
        s32 state = session->f5B10;

        if (state == 1) {
            s32 size = func_01EE7904((s32)session, session->f3A3C, (u8 *)*data, *length);

            session->f3A40 = state;
            *length = size;
        } else {
            if ((state >= 8 && state <= 10) || state == 6) {
                Message message;

                func_01F075F4(&message);
                take_message(&session->queue, &message);
                func_01F0760C(&message, 2);
            }
            break;
        }
    }
    case 1:
        if (session->f6360 == 0) {
            assert_fail(D_0019B460, 0x88A);
        }
        session->f6360(session->f3A3C, *data, *length, session, 0);
        func_01EE955C(session, 2);
        break;
    case 2:
        if (session->f6364 == 0) {
            assert_fail(D_0019B460, 0x8A3);
        }
        session->f6364(session->f3A3C, *data, *length, session, 0);
        func_01F0C4EC(session->f5B24);
        func_01EE955C(session, 0);
        break;
    case 4:
    case 5:
        if (session->f636C == 0) {
            assert_fail(D_0019B460, 0x8BA);
        }
        session->f636C(session->f3A3C, *data, *length, session, 0);
        break;
    case 8:
        assert_fail(D_0019B460, 0x8C5);
        break;
    case (u32)-1:
        assert_fail(D_0019B460, 0x8C9);
        break;
    default:
        assert_fail(D_0019B460, 0x8CD);
        break;
    }
    if (session->f5B20 == 0) {
        assert_fail(D_0019B460, 0x8D2);
    }
    if (session->f5B20 != 0) {
        session->f5B20->methods->f18(session->f5B20, 0);
        session->f5B20 = 0;
    }
    return session->f3A40;
}
