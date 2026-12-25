#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char player_names[10][16];
    char clan_tags[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 f10E[10];
} RoomTable;

extern RoomTable *match_setup;
extern s32 D_0021DBD8;
extern u8 D_172160[];
extern char *libc_strncpy(char *, char *, s32);
extern u8 func_00161320(void);
extern s32 dme_send_app(s32 kind, void *obj, s32 c, s32 e, s32 f, s32 g);

/* Writes the name and record into the table at index slot, or stages them on the stack when func_00161320 is 0. */
s32 func_L00_007700A8(s32 arg0, s32 slot, char *player_name, s32 arg3, s32 arg4, s32 arg5, char *clan_tag) {
    u8 message[0x20];
    u8 *tbl;

    if (func_00161320() != 0) {
        libc_strncpy(match_setup->player_names[slot], player_name, 16);
        match_setup->player_names[slot][15] = 0;
        match_setup->clan_tags[slot][0] = 0;
        if (clan_tag != NULL) {
            libc_strncpy(match_setup->clan_tags[slot], clan_tag, 4);
            match_setup->clan_tags[slot][4] = 0;
        }
        match_setup->fFA[slot] = arg4;
        match_setup->fF0[slot] = arg3;
        match_setup->f10E[slot] = arg5;
    } else {
        message[6] = arg5;
        *(s32 *)message = slot;
        message[5] = arg3;
        message[4] = arg4;
        libc_strncpy(message + 7, player_name, 16);
        message[0x16] = 0;
        libc_strncpy(message + 0x17, clan_tag, 4);
        message[0x1B] = 0;
        tbl = D_172160;
        if (*(s32 *)(tbl + 0x258) == 0) {
            dme_send_app(tbl[0x7F8] | 0x50, *(void **)(tbl + 8), *(s32 *)(tbl + 0x254), D_0021DBD8, 0x20, (s32)message);
        }
    }
    return 1;
}
