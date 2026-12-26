/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct WorldIdReply WorldIdReply;
struct WorldIdReply {
    char _p0[0x4];
    s32 world_id;
};

s32 net_game_set_world_id(s32);
s32 net_game_get_world_id();

/* Reply callback for a network request: if the stored value at D_00173AEC is not negative,
   replaces it with the word at +4 of the reply. */
void net_on_world_id_reply(WorldIdReply *reply) {
    if (net_game_get_world_id() >= 0) {
        net_game_set_world_id(reply->world_id);
    }
}
