/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. SIZE ours 500 / disc 496. BYTES 78/500 including the unmatched tail.
 * First differing words at +0x30, +0x5C, +0x6C, +0x94.
 * Review the control flow and delay slots.
 * Reproduce with python3 tools/check_func.py --version pal func_01ED0488 nonmatching/pal/net/func_01ED0488.c --diff
 */
#include "common.h"

typedef struct {
    s32 kind;
    s32 token;
    s32 flags;
    s32 accepted;
    u8 code;
    u8 pad11[3];
    s32 argument;
} ChannelNotice;

typedef struct {
    char pad00[0x14];
    u32 count;
    char pad18[0x28];
    void (*notify)(ChannelNotice *);
    s32 argument;
    char pad48[0x30];
    u8 slot;
    char pad79[3];
    s32 ready;
    char pad80[0x14];
    s32 token;
} ControlChannel;

typedef struct {
    char pad00[0x474];
    s32 handle;
} ControlSession;

typedef struct {
    char pad00[0x14];
    s32 (*getAddress)(s32, u16 *);
    char pad18[0x58];
    s32 (*getCount)(s32, u8, u32 *);
    s32 (*checkAddress)(s32, u8, u16, s32 *);
} ControlMethods;

extern ControlMethods *D_00167FBC;
extern ControlChannel *func_01ED2458(ControlSession *);
extern s32 func_01EA42D8(s32);
extern u16 *func_01ED0BE0(ControlSession *, u32);
extern s32 func_01ED0678(ControlSession *);
extern s32 func_01ED09B0(ControlSession *, ChannelNotice *);

s32 func_01ED0488(ControlSession *session)
{
    ChannelNotice notice;
    u16 address;
    s32 found = 0;
    u32 count = 0;
    s32 accepts = 0;
    s32 result;
    ControlChannel *channel = func_01ED2458(session);

    if (channel == NULL)
        return 0x17;
    result = func_01EA42D8(D_00167FBC->getAddress(session->handle, &address));
    if (result != 0)
        return result;
    if (address == 0xFFFE)
        return result;
    result = func_01EA42D8(D_00167FBC->checkAddress(session->handle, channel->slot, address, &accepts));
    if (result != 0 || !accepts)
        return result;
    result = func_01EA42D8(D_00167FBC->getCount(session->handle, channel->slot, &count));
    if (result != 0)
        return result;
    if (count < 2)
        return 0;
    if (channel->ready == 0) {
        u16 *keys = func_01ED0BE0(session, channel->slot);
        if (keys != NULL) {
            u32 total = channel->count;
            u16 *p;
            u32 i = 0;
            if (total != 0) {
                p = keys;
                do {
                    if (*p++ == 0xFFFE)
                        found = 1;
                    i++;
                } while (i < total);
            }
        }
        }
    if (channel->ready || found || channel->count + 1 == count) {
    notice.token = channel->token;
    notice.code = 0;
    notice.argument = channel->argument;
    notice.flags = 0x800;
    notice.kind = 0;
    notice.accepted = 0;
    if (channel->notify != NULL)
        channel->notify(&notice);
    if (notice.accepted) {
    notice.token = channel->token;
    if (channel->ready == 0) {
        result = func_01ED0678(session);
        if (result != 0)
            return result;
    }
    result = func_01ED09B0(session, &notice);
    return result;
    }
    }
    return 0;
}
