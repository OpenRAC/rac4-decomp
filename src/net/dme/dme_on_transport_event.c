/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 source; u8 kind; s32 first_word; s32 second_word; u8 f10; s16 f12; s32 f14; s32 user_data; } DmeMessageEvent;
extern void (*dme_message_callback)(DmeMessageEvent *);
extern s32 dme_message_user;
/* Passes a transport event (source, kind, two event words and a data block) with the saved user
   value to the registered message callback. */
void dme_on_transport_event(s32 source, u8 kind, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    DmeMessageEvent event;
    if (dme_message_callback != NULL) {
        event.source = source;
        event.kind = kind;
        event.first_word = arg2;
        event.second_word = arg3;
        event.f10 = arg4;
        event.f12 = arg5;
        event.f14 = arg6;
        event.user_data = dme_message_user;
        dme_message_callback(&event);
    }
}
