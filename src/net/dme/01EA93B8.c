/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 v; } __attribute__((packed)) PU32;
typedef struct { u8 b[0xB0]; } Body;

extern s32 D_21D9A0[];

/* Copies a 0xB4-byte record from payload into a stack buffer, sets its two callback fields, calls the handler in D_21D9A0 with it, and returns the record's first word. */
s32 func_01EA93B8(s32 a0, s32 a1, s32 a2, u8 *payload) {
    Body body;
    PU32 header;
    void (*callback)(void *);
    s32 *handlers;

    header = *(PU32 *)payload;
    body = *(Body *)(payload + 4);

    handlers = D_21D9A0;
    callback = (void (*)(void *))handlers[2];
    if (callback != 0) {
        *(s32 *)(body.b + 0xA8) = (s32)(payload + 0xB4);
        *(s32 *)(body.b + 0xAC) = handlers[3];
        callback(&body);
    }
    return header.v;
}
