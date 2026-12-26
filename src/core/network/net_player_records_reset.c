#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 owner_client;
    s32 create_data;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    u8 pad[0xAD0 - 0x10];
} PlayerRecord;

extern void libc_memset(void *, s32, s32);
extern s32 net_retained_client_get_id(void);
extern u8 net_retained_client_is_set(void);
extern PlayerRecord net_player_records[];
extern s32 net_player_records_level[];
extern s32 current_level;
s32 net_player_record_count = 0;

// Reset every slot whose key no longer matches, then publish the pending value.
void net_player_records_reset(void) {
    PlayerRecord *p;
    PlayerRecord *end;

    p = net_player_records;
    end = p + 10;
    net_player_record_count = 0;
    do {
        if (net_retained_client_is_set() == 0 || p->owner_client != net_retained_client_get_id()) {
            libc_memset(p, 0, 0xAD0);
            p->owner_client = -1;
            p->f8 = 0;
            p->fA = 0;
            p->fE = 0;
            p->create_data = 0;
        }
        p++;
    } while ((s32)p < (s32)end);
    if (current_level != 0) {
        net_player_records_level[0] = current_level;
    }
}
