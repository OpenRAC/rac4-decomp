/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 net_control_message_pack(u8 *arg0, u32 arg1, u32 *arg2, u8 arg3, u16 arg4, u32 arg5);
extern s32 net_data_message_pack(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6, void *arg7, u32 arg_sp0);
extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_conn_send_to_many(s32, s32 *, u32, s32, s32);

/* Packs a game message whose kind depends on arg3 and arg6, and sends it to every connected
   remote peer (state 3). Returns 0 or the error. */
s32 net_session_broadcast_game_message(u8 *session, u16 arg1, u16 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6)
{
    IovList spans;
    u8 buf[0x90];
    u16 spF0;
    u32 spF4;
    u8 *cursor;
    u8 kind;
    s32 hi;
    s32 result;
    s32 target_count;
    u32 i;
    u32 n;
    u32 length;
    u8 *peer;
    s32 link;

    cursor = buf;
    spF4 = 0;
    spF0 = arg1;
    if (arg6 == 1) {
        hi = 0xB;
        kind = 7;
    } else {
        hi = 0xD;
        kind = 9;
    }
    if (arg3 != 0) {
        kind = hi;
    }
    cursor += 2;
    if (kind == 7 || kind == 9) {
        result = net_control_message_pack(cursor, 0x85, &spF4, kind, arg2, arg1);
    } else {
        result = net_data_message_pack(cursor, 0x85, &spF4, kind, arg5, (u8)arg4, (void *)arg3, &spF0, 1);
    }
    if (result != 0) {
        return result;
    }
    dme_write_le16(buf, net_make_message_header(0xE, (u16)(spF4 + 2)));
    target_count = 0;
    length = spF4;
    spans.count = 0;
    spans.v[spans.count].p = buf;
    spans.total = 0;
    spans.v[spans.count].n = length + 2;
    spans.total += length + 2;
    spans.count++;
    n = *(u16 *)(session + 0x19C);
    peer = *(u8 **)(session + 0x184);
    for (i = result; i < n; i++, peer += 0x50) {
        if (*(s32 *)peer == 3 && ((link = *(s32 *)(peer + 4)) != 0 && *(s32 *)(peer + 0xC) != 0 || (link = *(s32 *)(peer + 8)) != 0 && *(s32 *)(peer + 0x10) != 0)) {
            (*(s32 **)(session + 0x194))[target_count++] = link;
        }
    }
    if (target_count != 0) {
        result = net_conn_send_to_many(*(s32 *)session, *(s32 **)(session + 0x194), target_count, 0xF000, (s32)&spans);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
