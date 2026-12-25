#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Request {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    struct Request *next_19c;
} Request;

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} PlayerSlot;

extern s32 libc_sprintf(char *, const char *, ...);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_L00_00709AC8(Request *request);

extern char D_00220B30[];
extern char D_00220B60[];
extern char D_00220B68[];
extern char D_00220B70[];
extern char D_00220B78[];
extern PlayerSlot mp_lobby_slots[];
extern s32 mp_lobby_message_types[];
s32 mp_lobby_id = 0xffffffff;
s32 mp_lobby_destination_kind = 0;

static __inline__ s32 find_slot(s32 id) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (id == mp_lobby_slots[i].f0) {
            break;
        }
    }
    if (i == 5) {
        i = -1;
    }
    return i;
}

/* Sends a joined player the lobby state (destination kind and lobby id, then per slot headset
   flag, local player count and id), records when it was sent, then sends the connection index of
   each slot. */
s32 mp_lobby_send_state(s32 player_id) {
    Request request;
    s32 result = 0;
    s32 slot = find_slot(player_id);

    if (slot != -1) {
        char *base = request.text_1b;
        char *text;
        s32 i;

        request.word_00 = mp_lobby_message_types[13];
        request.word_04 = 1;
        request.word_08 = player_id;
        if (mp_lobby_destination_kind == 1) {
            __builtin_memcpy(base, D_00220B68, 3);
            text = base + 2;
        } else if (mp_lobby_destination_kind == 2) {
            __builtin_memcpy(base, D_00220B70, 3);
            text = base + 2;
        } else {
            __builtin_memcpy(base, D_00220B78, 3);
            text = base + 2;
        }
        libc_sprintf(text, D_00220B60, mp_lobby_id);
        text += 9;
        for (i = 0; i < 5; i++) {
            if (mp_lobby_slots[i].f4) { *text = '+'; } else { *text = '-'; }
            text++;
            if (mp_lobby_slots[i].f8 == 1) {
                *text = '1';
            } else {
                *text = '2';
            }
            text++;
            libc_sprintf(text, D_00220B30, mp_lobby_slots[i].f0);
            text += 8;
        }
        result = func_L00_00709AC8(&request);
        if (result) {
            s32 time = func_0012FEB0(timer_get_ticks(), 0x24000);
            mp_lobby_slots[slot].f20 = 1;
            mp_lobby_slots[slot].f24 = time;
        } else {
            s32 time = func_0012FEB0(timer_get_ticks(), 0x24000);
            mp_lobby_slots[slot].f20 = 0;
            mp_lobby_slots[slot].f24 = time;
            mp_lobby_slots[slot].f28--;
        }
        request.word_00 = mp_lobby_message_types[14];
        text = base;
        for (i = 0; i < 5; i++) {
            libc_sprintf(text, D_00220B60, mp_lobby_slots[i].fC);
            text += 9;
        }
        func_L00_00709AC8(&request);
    }
    return result;
}
