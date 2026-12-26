/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x8]; s32 first_object_id; s32 object_count; } Ent;
typedef struct { char _p0[0x460]; s32 max_clients; } Grp;
typedef struct {
    char _p0[0x100];
    s32 max_objects;
    char _p1[0x34];
    Grp *f138;
    char _p2[0x40];
    s32 *objects_by_id;
} Ctx;

extern Grp *net_client_record_get(Grp *, s32);
extern Ctx *net_object_context;

/* Returns the first id of `count` consecutive object ids that no client's range covers and no
   object uses, or -1. */
s32 net_find_free_object_ids(u32 count) {
    Grp *conn;
    s32 i;
    s32 j;
    s32 is_free;

    if (count >= (u32)net_object_context->max_objects) {
        return -1;
    }
    conn = net_object_context->f138;
    if (conn == NULL) {
        return -1;
    }
    if (net_object_context->max_objects == (s32)count) {
        return -1;
    }
    i = 0;
    do {
        is_free = 1;
        for (j = 0; j < conn->max_clients; j++) {
            Ent *peer = net_client_record_get(conn, j);
            if (peer != NULL && i >= peer->first_object_id && i < peer->first_object_id + peer->object_count) {
                is_free = 0;
                break;
            }
        }
        if (is_free) {
            if (net_object_context->objects_by_id[i] == 0) {
                for (j = i + 1; j < i + (s32)count; j++) {
                    if (net_object_context->objects_by_id[j] != 0) {
                        is_free = 0;
                        break;
                    }
                }
                if (is_free) {
                    return i;
                }
            }
        }
        i++;
    } while (i < net_object_context->max_objects - count);
    return -1;
}
