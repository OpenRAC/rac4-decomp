#include "common.h"
#include "names/core.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void *libc_memset(void *, s32, s32);

typedef struct {
    s32 w[5];
    u8 *payload;
    s32 f18;
} ServerMessage;

typedef struct {
    s32 f0;
    ServerMessage h;
    u8 buf[0x400];
} QueuedServerMessage;

extern void net_server_message_push(QueuedServerMessage *);

/* Copies a request record and up to 0x400 bytes of its payload into a local buffer and submits
   it through `net_server_message_push`. */
void net_on_server_message(ServerMessage *record) {
    QueuedServerMessage message;
    u32 length;

    libc_memset(&message, 0, 0x420);
    length = 0x400;
    if (*(u16 *)((u8 *)record + 0x12) < 0x401) {
        length = *(u16 *)((u8 *)record + 0x12);
    }
    libc_memcpy(message.buf, record->payload, length);
    message.h = *record;
    message.h.payload = message.buf;
    net_server_message_push(&message);
}
