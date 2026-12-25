/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0; u8 f4; s32 f8; s32 fC; u8 f10; s16 f12; s32 f14; s32 f18; } Type1;
extern void (*dme_message_callback)(Type1 *);
extern s32 dme_message_user;
/* Passes a transport event (source, kind, two event words and a data block) with the saved user
   value to the registered message callback. */
void dme_on_transport_event(s32 source, u8 kind, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Type1 event;
    if (dme_message_callback != NULL) {
        event.f0 = source;
        event.f4 = kind;
        event.f8 = arg2;
        event.fC = arg3;
        event.f10 = arg4;
        event.f12 = arg5;
        event.f14 = arg6;
        event.f18 = dme_message_user;
        dme_message_callback(&event);
    }
}
