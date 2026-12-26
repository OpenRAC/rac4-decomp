#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { u8 in_use; u8 pad[0x41F]; } ServerMessage;
typedef struct { u8 pad0[0x8D8]; ServerMessage s[3]; } ServerMessageTable;
typedef struct { s32 w[7]; } Head;
typedef struct { s32 w[0x100]; } Body;

extern ServerMessageTable online_session_state[];
extern u8 net_server_message_records[];

// Copies the record at arg0 into the first free slot of the table and marks that slot used.
void net_server_message_push(u8 *arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (online_session_state->s[i].in_use == 0) {
            break;
        }
    }
    if (i < 3) {
        *(Head *)(net_server_message_records + i * 0x420) = *(Head *)(arg0 + 4);
        *(Body *)(net_server_message_records + 0x1C + i * 0x420) = *(Body *)(arg0 + 0x20);
        ((ServerMessageTable *)((u8 *)online_session_state + i * 0x420))->s[0].in_use = 1;
    }
}
