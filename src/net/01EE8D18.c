/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"


extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_0011A5D0(u8 *, u8 *);
extern void func_0011A9EC(void *, void *);
extern s32 func_0011AB04(u8 *);
extern void func_01F0C090(const char *, s32);
extern u8 D_0019B460[];
extern u8 D_0019B540[];
extern s64 D_0019B558[];
extern u8 D_0019B570[];
extern u8 D_0019B578[];
extern u8 D_0019B5C8[];
extern u8 D_0019B608[];
extern u8 D_0019B658[];
extern u8 D_0019B678[];

/* Builds a record from the table at D_0019B558, folds in the tables below it and sends the result to arg2. */
s32 func_01EE7904(s32 arg0, s32 arg1, u8 *arg2, s32 length) {
    u8 buf[0x80];
    s64 sp80[0x40];

    ((void (*)(s8 *, s8 *, ...))func_0011D920)((s8 *)buf, (s8 *)D_0019B540, arg1);
    __builtin_memcpy(sp80, D_0019B558, 22);
    func_0011A5D0((u8 *)sp80, D_0019B570);
    func_0011A5D0((u8 *)sp80, D_0019B578);
    func_0011A5D0((u8 *)sp80, D_0019B5C8);
    func_0011A5D0((u8 *)sp80, buf);
    func_0011A5D0((u8 *)sp80, D_0019B608);
    func_0011A5D0((u8 *)sp80, D_0019B5C8);
    func_0011A5D0((u8 *)sp80, D_0019B658);
    func_0011A5D0((u8 *)sp80, D_0019B678);
    if ((u32)func_0011AB04((u8 *)sp80) >= 0x200U) {
        func_01F0C090(D_0019B460, 0x5BA);
    }
    func_0011A9EC(arg2, sp80);
    return func_0011AB04(arg2);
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

typedef struct Reply Reply;

typedef struct {
    u8 pad00[0x18];
    void (*f18)(Reply *, s32);
} ReplyMethods;

struct Reply {
    ReplyMethods *methods;
};

typedef struct Session Session;
typedef void (*Handler)(s32, s32, s32, Session *, s32);

struct Session {
    u8 pad0000[0x3538];
    Queue queue;
    u8 pad3A10[0x3A3C - 0x3A10];
    s32 f3A3C;
    u32 f3A40;
    u8 pad3A44[0x5B10 - 0x3A44];
    s32 f5B10;
    u8 pad5B14[0x5B20 - 0x5B14];
    Reply *f5B20;
    u8 f5B24[0x6360 - 0x5B24];
    Handler f6360;
    Handler f6364;
    s32 f6368;
    Handler f636C;
};


extern void func_0011A518(void *, s32, s32);
extern void func_01EE955C(Session *, s32);
extern void func_01EED528(s32);
extern void func_01F075F4(void *);
extern void func_01F0760C(void *, s32);
extern void func_01F0C4EC(void *);
extern s32 func_01F0C7D4(void *, s32 *, s32 *);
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
            func_0011A518(&queue->items[i], 0, sizeof(Message));
            queue->used[i] = 0;
            count = &queue->count;
            (*count)--;
            break;
        }
    }
}

/* Fetches the answer to the running request and hands it to the handler for its status; returns the status, 0 if there is no answer. */
s32 func_01EE8D18(Session *session, s32 *data, s32 *length) {
    u32 status;

    if (!func_01F0C7D4(session->f5B24, data, length)) {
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
            func_01F0C090(D_0019B460, 0x88A);
        }
        session->f6360(session->f3A3C, *data, *length, session, 0);
        func_01EE955C(session, 2);
        break;
    case 2:
        if (session->f6364 == 0) {
            func_01F0C090(D_0019B460, 0x8A3);
        }
        session->f6364(session->f3A3C, *data, *length, session, 0);
        func_01F0C4EC(session->f5B24);
        func_01EE955C(session, 0);
        break;
    case 4:
    case 5:
        if (session->f636C == 0) {
            func_01F0C090(D_0019B460, 0x8BA);
        }
        session->f636C(session->f3A3C, *data, *length, session, 0);
        break;
    case 8:
        func_01F0C090(D_0019B460, 0x8C5);
        break;
    case (u32)-1:
        func_01F0C090(D_0019B460, 0x8C9);
        break;
    default:
        func_01F0C090(D_0019B460, 0x8CD);
        break;
    }
    if (session->f5B20 == 0) {
        func_01F0C090(D_0019B460, 0x8D2);
    }
    if (session->f5B20 != 0) {
        session->f5B20->methods->f18(session->f5B20, 0);
        session->f5B20 = 0;
    }
    return session->f3A40;
}
