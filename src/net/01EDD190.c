/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef void (*LCallback)(void *reply, void *context);
extern LCallback D_001BCBC8[];
extern void *D_001BC9D0[];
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
extern s32 D_00169CD0;
extern s32 D_0021D994;
extern s32 D_0021D998;
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01ED5DD0(s32, s32, s32, void *);

/* Copies the request into a reply message, adds the next chunk of the buffer, notifies the lobby callback and sends it. */
s32 func_01EDD190(void *connection, s32 index, s32 client, void *data) {
    VReply *reply = data;
    VMessage message;
    s32 length;

    message.offset = reply->offset;
    message.length = 0;
    message.field04 = reply->field04;
    message.more = reply->more;
    message.status = reply->status;
    func_0011A370(message.name, reply->name, sizeof(message.name));
    if (message.more != 0) {
        length = D_0021D998 - message.offset;
        if (length > 0x1D0) {
            length = 0x1D0;
        }
        message.length = length;
        func_0011A370(message.data, (void *)(D_0021D994 + message.offset), length);
    }
    if (D_00169CD0 != 1) {
        message.status = -0x3C6;
    }
    if (D_001BCBC8[0]) {
        D_001BCBC8[0](&message, D_001BC9D0[0]);
    }
    func_01ED5DD0(1, 0xA8, sizeof(message), &message);
    return 0x28;
}
