/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-gcse */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 buffer, capacity, f8;
    s32 fC;
} Message;

typedef struct Source Source;

typedef struct {
    u8 pad0[0x18];
    s32 (*get_receive_buffer)(Source *, s32, Message *);
} SourceOps;

struct Source {
    SourceOps *methods;
};

typedef struct Sink Sink;

typedef struct {
    u8 pad0[0x30];
    s32 (*receive)(Sink *, s32, s32, s32 *, s32 *);
} SinkOps;

struct Sink {
    u8 pad0[8];
    SinkOps *methods;
};

typedef struct {
    u8 pad0[0x20];
    Sink *socket;
    u8 pad24[0xC];
    s32 content_length;
    u8 pad34[0x8ABC - 0x34];
    Source *listener;
    s32 listener_context;
} Obj;

extern char str_chttp_cpp[];
extern void assert_fail(const char *, s32);
extern void web_set_error(s32);
extern void http_connection_on_data(Obj *, s32, s32, s32);

/* Takes the next message from the source and hands it to the sink; what the sink took is passed on, error 0x15 is raised if it
 * refuses. Returns 1 when the message was empty, else what the sink wrote. Only the first word of done is used. */
s32 http_connection_read_body(Obj *obj) {
    s32 done[2];
    Message message;
    s32 taken;

    done[0] = 0;
    if (obj->socket == NULL) {
        assert_fail(str_chttp_cpp, 0x228);
    }
    if (obj->listener == NULL) {
        assert_fail(str_chttp_cpp, 0x22C);
    } else {
        message.buffer = 0;
        message.capacity = 0;
        if (obj->listener->methods->get_receive_buffer(obj->listener, obj->listener_context, &message)) {
            taken = 0;
            if (message.capacity == 0) {
                done[0] = 1;
                /* FAKEMATCH: equal arms: the disc loads f30 in front of the call and does not use it. The test stays until the
                 * jump pass behind register allocation merges the two calls; that pass takes the branch and leaves the load. */
            } else if ((obj->content_length != 0 ? obj->socket->methods->receive(obj->socket, message.buffer, message.capacity, &taken, done)
                                      : obj->socket->methods->receive(obj->socket, message.buffer, message.capacity, &taken, done)) == 0) {
                web_set_error(0x15);
            } else if (taken != 0) {
                http_connection_on_data(obj, message.f8, message.buffer, taken);
            }
        }
    }
    return done[0];
}
