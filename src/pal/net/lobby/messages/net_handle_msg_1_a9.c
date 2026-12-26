/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_001819F8. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef void (*LobbyCallback)(void *reply, void *context);
extern LobbyCallback net_msg_1_a9_callback[124];
extern void *net_msg_1_a9_context[124];
typedef enum { VOICE_STATUS_OK } VoiceStatus;

typedef struct {
    s32 offset;
    s32 field04;
    s32 more;
    VoiceStatus status;
    char name[0x15];
} VoiceReply;

typedef struct {
    u8 data[0x1D0];
    s32 offset;
    s32 length;
    s32 field04;
    s32 more;
    s32 status;
    char name[0x15];
    u8 pad1F9[3];
} VoiceMessage;

extern s32 net_lobby_state;
extern s32 net_upload_source_address;
extern s32 net_upload_total_length;
extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_send_message(s32, s32, s32, void *);

/* Handler for message 0xA9 of class 1: copies the request into a reply, adds the next chunk (up
   to 0x1D0 bytes) of the buffer being sent, tells the application's callback and sends the
   reply. Returns the request size, 0x28 bytes. */
s32 net_handle_msg_1_a9(void *connection, s32 index, s32 client, void *request) {
    VoiceReply *reply = request;
    VoiceMessage response;
    s32 length;

    response.offset = reply->offset;
    response.length = 0;
    response.field04 = reply->field04;
    response.more = reply->more;
    response.status = reply->status;
    libc_memcpy(response.name, reply->name, sizeof(response.name));
    if (response.more != 0) {
        length = net_upload_total_length - response.offset;
        if (length > 0x1D0) {
            length = 0x1D0;
        }
        response.length = length;
        libc_memcpy(response.data, (void *)(net_upload_source_address + response.offset), length);
    }
    if (net_lobby_state != 1) {
        response.status = -0x3C6;
    }
    if (net_msg_1_a9_callback[104]) {
        net_msg_1_a9_callback[104](&response, net_msg_1_a9_context[104]);
    }
    net_send_message(1, 0xA8, sizeof(response), &response);
    return 0x28;
}
