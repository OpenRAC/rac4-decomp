#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 w[7]; } Head;
typedef struct { s32 w[0x100]; } Body;
typedef struct { u8 in_use; u8 pad[3]; Head h; Body b; } ServerMessage;
typedef struct { u8 pad0[0x8D8]; ServerMessage s[3]; } ServerMessageTable;

extern void libc_memset(void *, s32, s32);
extern ServerMessageTable online_session_state[];
extern u8 net_server_message_last_record[];

// Moves each table slot's record, data block and flag down one slot, then clears the two work buffers.
void net_server_message_pop(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        *(Head *)((u8 *)&online_session_state->s[0].h + i * 0x420) = *(Head *)((u8 *)&online_session_state->s[1].h + i * 0x420);
        *(Body *)((u8 *)&online_session_state->s[0].b + i * 0x420) = *(Body *)((u8 *)&online_session_state->s[1].b + i * 0x420);
        online_session_state->s[i].in_use = online_session_state->s[i + 1].in_use;
    }
    libc_memset(net_server_message_last_record, 0, 0x1C);
    libc_memset(net_server_message_last_record + 0x1C, 0, 0x400);
    net_server_message_last_record[-4] = 0;
}
