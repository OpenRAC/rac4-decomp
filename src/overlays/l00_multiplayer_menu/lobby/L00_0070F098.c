/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from the prior local draft; share the final return through done. */
typedef struct {
    u8 pad0[8];
    s32 senderId;
    u8 padC[0xF];
    char text[0x12];
    u8 separator;
    char name[1];
} MenuResponse;
u8 D_00220B14 __attribute__((weak)) = 0;
u8 D_00220B15 __attribute__((weak)) = 0;
s32 mp_lobby_destination_kind __attribute__((weak)) = 0;
s32 mp_lobby_channel_id __attribute__((weak)) = -1;
s32 mp_lobby_destination_channel __attribute__((weak)) = -1;
s32 mp_lobby_destination_game __attribute__((weak)) = -1;
u8 mp_lobby_destination_locked __attribute__((weak)) = 0;
extern s32 mp_lobby_slots[];
extern char D_00220B38[];
extern char D_00220B50[];
extern char mp_lobby_destination_password[8];
extern void mp_lobby_host_time_stamp(void);
extern s32 func_0011D9A8(const char *, const char *, ...);
extern char *libc_strcpy(char *, const char *);

/* Apply a response to the pending multiplayer menu request. */
s32 func_L00_0070F098(s32 event, MenuResponse *msg) {
    s32 n;
    mp_lobby_host_time_stamp();
    if (event == 0 && D_00220B14 != 0 && msg->senderId == mp_lobby_slots[0]) {
        if (func_0011D9A8(msg->text, D_00220B38, &mp_lobby_channel_id) == 1) {
            mp_lobby_destination_kind = 1;
            D_00220B15 = 1;
        } else {
            n = func_0011D9A8(msg->text, D_00220B50, &mp_lobby_destination_channel, &mp_lobby_destination_game);
            if (n != 2) {
                goto done;
            }
            mp_lobby_destination_locked = 0;
            mp_lobby_destination_password[0] = 0;
            if (msg->separator == ':') {
                mp_lobby_destination_locked = 1;
                libc_strcpy(mp_lobby_destination_password, msg->name);
            }
            mp_lobby_destination_kind = n;
            D_00220B15 = 1;
        }
        D_00220B14 = 0;
    }
done:
    return 2;
}

