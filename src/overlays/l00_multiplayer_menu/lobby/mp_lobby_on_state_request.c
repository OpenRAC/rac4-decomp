#include "common.h"

#include "pal/l00_menu_queue.h"
#include "pal/request_761c88.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern MenuQueueNode *mp_message_deferred_head;

typedef struct LobbyPlayerSlot {
    s32 id;
    u8 sign;
    s32 team;
    u8 padC[0x18];
    s32 f24;
    u8 pad28[0x4];
} LobbyPlayerSlot;

extern s32 libc_sscanf(void *p, const char *fmt, ...);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern void mp_lobby_host_time_stamp(void);
extern void mp_lobby_send_destination_request(void);
extern void func_L00_0070D1A0(void);
extern void mp_lobby_send_state_reply(s32 id, s32 full);
extern LobbyPlayerSlot mp_lobby_slots[];
extern char mp_lobby_id_prefix_format[];
extern char mp_lobby_id_format[];
/* Keep the retail gp-relative loads. The strong definitions are in L00_007130A8.c. */
s32 mp_lobby_id __attribute__((weak)) = 0;
s32 mp_lobby_destination_kind __attribute__((weak)) = 0;

/* Parses a player-slot update from the request text when status is 2, else looks the request up in the queue. */
s32 mp_lobby_on_state_request(s32 status, PalRequest761C88 *req)
{
    s32 ids[5];
    u8 signs[5];
    s32 teams[5];
    s32 value;
    s32 ok;
    s32 i;
    s32 j;
    s32 changed;
    s32 full;
    u8 *p;
    s32 ret = 1;
    PalRequest761C88 *r;

    if (~mp_lobby_slots[0].id == 0) {
        return 2;
    }
    mp_lobby_host_time_stamp();
    if (status == 2) {
        ok = 1;
        p = (u8 *)req->text_1b;
        if ((*p == 'R' && mp_lobby_destination_kind != 1) || (*p == 'G' && mp_lobby_destination_kind != 2)) {
            mp_lobby_send_destination_request();
        }
        p += 2;
        if (libc_sscanf(p, mp_lobby_id_prefix_format, &value) != 1 || value != mp_lobby_id) {
            ok = 0;
        }
        if (ok) {
            p += 9;
            for (i = 0; ok && i < 5; i++) {
                if (*p == '-') {
                    signs[i] = 0;
                } else if (*p == '+') {
                    signs[i] = 1;
                } else {
                    ok = 0;
                }
                if (ok) {
                    p++;
                    if (*p == '1') {
                        teams[i] = 1;
                    } else if (*p == '2') {
                        teams[i] = 2;
                    } else {
                        ok = 0;
                    }
                    if (ok) {
                        p++;
                        if (libc_sscanf(p, mp_lobby_id_format, &ids[i]) != 1) {
                            ok = 0;
                        } else {
                            p += 8;
                        }
                    }
                }
            }
        }
        full = 0;
        if (ok && mp_lobby_slots[0].id == ids[0]) {
            changed = 0;
            for (j = 0; j < 5; j++) {
                if (mp_lobby_slots[j].id != ids[j]) {
                    changed = 1;
                }
                mp_lobby_slots[j].id = ids[j];
                mp_lobby_slots[j].sign = signs[j];
                mp_lobby_slots[j].team = teams[j];
            }
            if (changed) {
                func_L00_0070D1A0();
            }
            mp_lobby_slots[0].f24 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
            full = 1;
        }
        mp_lobby_send_state_reply(req->word_08, full);
        ret = 2;
    } else {
        mp_lobby_slots[0].f24 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        for (r = (PalRequest761C88 *)mp_message_deferred_head; r != NULL; r = r->next_19c) {
            if (r->word_00 == req->word_00 && r->word_08 == req->word_08) {
                ret = 2;
                break;
            }
        }
    }
    return ret;
}
