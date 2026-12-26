/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 v; } __attribute__((packed)) PU32Us;
typedef struct { u8 b[0xB0]; } BodyUs;

extern s32 dme_control_handler_table[];

/* Copies the record from the payload, sets its data pointer and user value, hands it to the
   registered handler in slot 0 and returns the record's first word. */
s32 dme_handle_control_33(s32 a0, s32 a1, s32 a2, u8 *payload) {
    BodyUs body;
    PU32Us header;
    void (*callback)(void *);
    s32 *handlers;

    header = *(PU32Us *)payload;
    body = *(BodyUs *)(payload + 4);

    handlers = dme_control_handler_table;
    callback = (void (*)(void *))handlers[0];
    if (callback != 0) {
        *(s32 *)(body.b + 0xA8) = (s32)(payload + 0xB4);
        *(s32 *)(body.b + 0xAC) = handlers[1];
        callback(&body);
    }
    return header.v;
}
