#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct PlayerObjectData {
    u8 pad0[0x54];
    s32 player_id;
} PlayerObjectData;

typedef struct PlayerObject {
    u8 pad0[0x1C];
    PlayerObjectData *player_data;
} PlayerObject;

typedef struct PlayerRecord {
    s32 f0;
    s32 create_data;
    u8 pad8[4];
    s16 release_pending;
} PlayerRecord;

extern s32 net_object_get_data(void *arg0);
extern s32 net_player_records[];
s32 net_player_record_count = 0;

/* Bumps the global counter, looks up a slot through `net_object_get_data`, and on a hit marks its entry and clears the flag at +4. */
void net_on_player_object_destroyed(void) {
    PlayerObject *obj;
    PlayerRecord *elem;

    net_player_record_count = net_player_record_count + 1;
    obj = 0;
    if (net_object_get_data(&obj) == 0) {
        elem = (PlayerRecord *)((u8 *)net_player_records + obj->player_data->player_id * 0xAD0);
        if (elem != 0) {
            elem->release_pending = 1;
            if (elem->create_data != 0) {
                elem->create_data = 0;
            }
        }
    }
}
