/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct Ent Ent;
struct Ent {
    s32 key;
    u8 pad[0x34];
    Ent *next;
};

typedef struct Blk Blk;
struct Blk {
    u8 pad[8];
    Ent *list;
    u8 pad2[8];
    Blk *next;
};

typedef struct {
    u8 pad[0x28];
    Blk *blocks;
} Owner;

/* Searches all queues for the registered RPC server with the given id. Returns 0 if none. */
Ent *sif_rpc_search_svdata(s32 server_id, Owner *rpc_data) {
    Blk *queue;
    Ent *server;

    for (queue = rpc_data->blocks; queue != 0; queue = queue->next) {
        for (server = queue->list; server != 0; server = server->next) {
            if (server->key == server_id) {
                return server;
            }
        }
    }
    return 0;
}
