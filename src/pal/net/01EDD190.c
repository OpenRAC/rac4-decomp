/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_001819F8. */
#include "common.h"

typedef void (*LobbyCallback)(void *reply, void *context);
extern LobbyCallback D_001BCAA8[124];
extern void *D_001BC8B0[124];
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

extern s32 D_00169CD0;
extern s32 D_0021DA14;
extern s32 D_0021DA18;
extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01ED5DD0(s32, s32, s32, void *);

s32 func_01EDD190__pal(void *connection, s32 index, s32 client, void *data) {
    VoiceReply *reply = data;
    VoiceMessage message;
    s32 length;

    message.offset = reply->offset;
    message.length = 0;
    message.field04 = reply->field04;
    message.more = reply->more;
    message.status = reply->status;
    func_0011A370(message.name, reply->name, sizeof(message.name));
    if (message.more != 0) {
        length = D_0021DA18 - message.offset;
        if (length > 0x1D0) {
            length = 0x1D0;
        }
        message.length = length;
        func_0011A370(message.data, (void *)(D_0021DA14 + message.offset), length);
    }
    if (D_00169CD0 != 1) {
        message.status = -0x3C6;
    }
    if (D_001BCAA8[104]) {
        D_001BCAA8[104](&message, D_001BC8B0[104]);
    }
    func_01ED5DD0(1, 0xA8, sizeof(message), &message);
    return 0x28;
}
