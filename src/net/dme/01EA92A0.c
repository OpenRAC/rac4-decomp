/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 v; } __attribute__((packed)) PU32Us;
typedef struct { u8 b[0xB0]; } BodyUs;

extern s32 D_0021D9A0[];

/* Copies the record from the payload, sets its data pointer and user value, hands it to the
   registered handler in slot 0 and returns the record's first word. */
s32 func_01EA92A0(s32 a0, s32 a1, s32 a2, u8 *payload) {
    BodyUs body;
    PU32Us header;
    void (*callback)(void *);
    s32 *handlers;

    header = *(PU32Us *)payload;
    body = *(BodyUs *)(payload + 4);

    handlers = D_0021D9A0;
    callback = (void (*)(void *))handlers[0];
    if (callback != 0) {
        *(s32 *)(body.b + 0xA8) = (s32)(payload + 0xB4);
        *(s32 *)(body.b + 0xAC) = handlers[1];
        callback(&body);
    }
    return header.v;
}
