/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    char _p0[0x28];
    s32 f28;
    s32 f2C;
} Entry30;

typedef struct {
    char _p0[0xF8];
    u32 fF8;
    u32 fFC;
    u32 f100;
    u32 f104;
    u32 f108;
    char _p10C[0x158 - 0x10C];
    s32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    Entry30 *f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 objects_by_id;
} Ctx;

extern Ctx *net_object_context;
extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_map_transport_error(s32);

/* Allocates every buffer of the session context; returns the first nonzero status, else 0. */
s32 net_alloc_buffers(void) {
    u32 i;

    if (net_object_context->fF8 != 0 && net_object_context->fFC != 0) {
        s32 r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f158, net_object_context->fF8 * 4));
        if (r != 0) {
            return r;
        }
        r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f15C, net_object_context->fF8 * 4));
        if (r != 0) {
            return r;
        }
        r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f160, net_object_context->fF8 * 4));
        if (r != 0) {
            return r;
        }
        r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f168, net_object_context->fF8 * net_object_context->fFC * 32));
        if (r != 0) {
            return r;
        }
        r = dme_map_transport_error(dme_heap_calloc((s32 *)&net_object_context->f16C, net_object_context->fF8 * 48));
        if (r != 0) {
            return r;
        }
        for (i = 0; i < net_object_context->fF8; i++) {
            r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f16C[i].f28, net_object_context->fFC * 4));
            if (r != 0) {
                return r;
            }
            r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f16C[i].f2C, net_object_context->fFC * 4));
            if (r != 0) {
                return r;
            }
        }
    }
    if (net_object_context->f100 != 0) {
        s32 r = dme_map_transport_error(dme_heap_calloc(&net_object_context->objects_by_id, net_object_context->f100 * 4));
        if (r != 0) {
            return r;
        }
    }
    if (net_object_context->f104 != 0) {
        s32 r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f164, net_object_context->f104 * 4));
        if (r != 0) {
            return r;
        }
    }
    if (net_object_context->f108 != 0) {
        s32 r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f170, net_object_context->f108 * 4));
        if (r != 0) {
            return r;
        }
        r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f174, net_object_context->f108 * 4));
        if (r != 0) {
            return r;
        }
        r = dme_map_transport_error(dme_heap_calloc(&net_object_context->f178, net_object_context->f108 * 4));
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
