/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 v; } __attribute__((packed)) UnalignedWord;
typedef struct { u8 b[0xB0]; } Body;

extern s32 dme_control_handler_table_short[];

/* Copies a 0xB4-byte record from payload into a stack buffer, sets its two callback fields, calls the handler in `dme_control_handler_table_short` with it, and returns the record's first word. */
s32 dme_handle_control_34(s32 a0, s32 a1, s32 a2, u8 *payload) {
    Body body;
    UnalignedWord header;
    void (*callback)(void *);
    s32 *handlers;

    header = *(UnalignedWord *)payload;
    body = *(Body *)(payload + 4);

    handlers = dme_control_handler_table_short;
    callback = (void (*)(void *))handlers[2];
    if (callback != 0) {
        *(s32 *)(body.b + 0xA8) = (s32)(payload + 0xB4);
        *(s32 *)(body.b + 0xAC) = handlers[3];
        callback(&body);
    }
    return header.v;
}
