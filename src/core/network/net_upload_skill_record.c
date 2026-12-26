#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 pad0[0xC4]; char name[0x568]; u8 skill_upload_pending; u8 pad62D[3]; s32 skill_upload_status; } Net;
typedef struct { u8 pad0[0x28]; s32 checksum; s32 unk2C; u8 unk30; u8 pad31[3]; } Info;
extern Net online_session_state;
extern s32 D_0021DA64;
extern s32 D_0021DA68;
extern u8 D_0021DA6C;
extern u8 D_0021DA6C__lui;
extern u16 net_stats_packet_header[];
extern void net_on_skill_upload_reply();
extern s32 libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_send_request_1_11(u8 *, s32, s32);
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern void net_run_wait_begin_callback(void);
extern void net_run_wait_update_callback(void);
// Fills a 0x126-byte packet (two-byte header, the name at +0xC4 of `online_session_state`), stamps the
// 0x34-byte block at info with a bitwise CRC-32 of its first 0x28 bytes (xored with
// 0x1725DFAD, then with the D_0021DA64 key words), copies it in at +0x26 and sends it
// with `net_on_skill_upload_reply` as callback. With wait, polls until the +0x62C flag clears: 0 on a
// `net_get_last_result` error, a 5000-tick timeout or a set +0x630 field, else 1.
s32 net_upload_skill_record(u8 *info, s32 wait) {
    u8 buf[0x126];
    u8 *p;
    s32 crc;
    s32 i;
    s32 start;
    s32 ok;
    s32 z;
    s32 poly;

    D_0021DA6C = D_0021DA6C__lui;
    libc_memset(buf, 0, 0x126);
    *(u16 *)buf = net_stats_packet_header[0];
    libc_strcpy((char *)buf + 0x15, online_session_state.name);
    online_session_state.skill_upload_pending = 1;
    crc = -1;
    poly = 0xEDB88320;
    for (p = info; p < info + 0x28; p++) {
        crc ^= *p;
        for (i = 7; i >= 0; i--) {
            if (crc & 1) {
                crc = (crc >> 1) ^ poly;
            } else {
                crc >>= 1;
            }
        }
    }
    crc ^= 0x1725DFAD;
    *(s32 *)(info + 0x28) = D_0021DA64 ^ (crc & 0xFFFF);
    *(s32 *)(info + 0x2C) = D_0021DA68 ^ ((u32)crc >> 16);
    z = D_0021DA6C == 0;
    info[0x30] = crc ^ z;
    memcpy(buf + 0x26, info, 0x34);
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_11(buf, (s32)net_on_skill_upload_reply, 0));
    if (wait == 0) {
        return 1;
    }
    net_run_wait_begin_callback();
    ok = 1;
    while (online_session_state.skill_upload_pending != 0) {
        if (net_get_last_result() != 0) {
            ok = 0;
            break;
        }
        net_run_wait_update_callback();
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start >= 0x1389) {
            ok = 0;
            break;
        }
    }
    online_session_state.skill_upload_pending = 0;
    if (ok != 0 && online_session_state.skill_upload_status != 0) {
        ok = 0;
    }
    return ok;
}
