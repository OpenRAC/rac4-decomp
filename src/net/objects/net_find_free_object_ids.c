/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x8]; s32 f8; s32 fC; } Ent;
typedef struct { char _p0[0x460]; s32 f460; } Grp;
typedef struct {
    char _p0[0x100];
    s32 f100;
    char _p1[0x34];
    Grp *f138;
    char _p2[0x40];
    s32 *f17C;
} Ctx;

extern Grp *func_01EC8EA8(Grp *, s32);
extern Ctx *net_object_context;

/* Returns the first id of `count` consecutive object ids that no client's range covers and no
   object uses, or -1. */
s32 net_find_free_object_ids(u32 count) {
    Grp *conn;
    s32 i;
    s32 j;
    s32 is_free;

    if (count >= (u32)net_object_context->f100) {
        return -1;
    }
    conn = net_object_context->f138;
    if (conn == NULL) {
        return -1;
    }
    if (net_object_context->f100 == (s32)count) {
        return -1;
    }
    i = 0;
    do {
        is_free = 1;
        for (j = 0; j < conn->f460; j++) {
            Ent *peer = func_01EC8EA8(conn, j);
            if (peer != NULL && i >= peer->f8 && i < peer->f8 + peer->fC) {
                is_free = 0;
                break;
            }
        }
        if (is_free) {
            if (net_object_context->f17C[i] == 0) {
                for (j = i + 1; j < i + (s32)count; j++) {
                    if (net_object_context->f17C[j] != 0) {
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
    } while (i < net_object_context->f100 - count);
    return -1;
}
