/* cflags: -O2 -G8 -fno-schedule-insns */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    s16 fA;
    s16 release_pending;
    s16 fE;
    u8 pad[0xAD0 - 0x10];
} PlayerRecord;

extern void net_player_record_release(void *arg0);
extern PlayerRecord net_player_records[];
s32 net_player_record_count = 0;

/* Releases every one of the ten player records that is marked in use and lowers the in-use count
   for each. */
void net_player_records_release_all(void) {
    PlayerRecord *record;
    PlayerRecord *end;

    record = net_player_records;
    end = record + 10;
    do {
        if (record->release_pending != 0) {
            net_player_record_count = net_player_record_count - 1;
            net_player_record_release(record);
            record->release_pending = 0;
        }
        record++;
    } while ((s32)record < (s32)end);
}
