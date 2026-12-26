/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef void (*LCallback)(void *reply, void *context);
extern LCallback net_msg_1_a9_callback[];
extern void *net_msg_1_a9_context[];
typedef enum { VS_OK } VStatus;
typedef struct {
    s32 offset;
    s32 field04;
    s32 more;
    VStatus status;
    char name[0x15];
} VReply;
typedef struct {
    u8 data[0x1D0];
    s32 offset;
    s32 length;
    s32 field04;
    s32 more;
    s32 status;
    char name[0x15];
    u8 pad1F9[3];
} VMessage;
extern s32 net_lobby_state;
extern s32 net_upload_source_address;
extern s32 net_upload_total_length;
extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_send_message(s32, s32, s32, void *);

/* Handler for message 0xA9 of class 1: copies the request into a reply, adds the next chunk (up
   to 0x1D0 bytes) of the buffer being sent, tells the application's callback and sends the
   reply. Returns the request size, 0x28 bytes. */
s32 net_handle_msg_1_a9(void *connection, s32 index, s32 client, void *request) {
    VReply *reply = request;
    VMessage response;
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
    if (net_msg_1_a9_callback[0]) {
        net_msg_1_a9_callback[0](&response, net_msg_1_a9_context[0]);
    }
    net_send_message(1, 0xA8, sizeof(response), &response);
    return 0x28;
}
