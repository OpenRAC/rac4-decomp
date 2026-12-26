/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_heap_free(s32 *);

typedef struct {
    u8 pad[0x28];
    s32 a;
    s32 b;
} Ent;

typedef struct {
    u8 pad0[0xF8];
    u32 nF8;
    u8 pad1[0x158 - 0xFC];
    s32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    Ent *f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
} Obj;

extern Obj *net_object_context[];

// Releases the optional blocks of the active object and of its per-entry list, then the trailing blocks.
s32 net_free_buffers(void) {
    u32 n;

    if (net_object_context[0]->f158 != 0) {
        dme_heap_free(&net_object_context[0]->f158);
    }
    if (net_object_context[0]->f15C != 0) {
        dme_heap_free(&net_object_context[0]->f15C);
    }
    if (net_object_context[0]->f160 != 0) {
        dme_heap_free(&net_object_context[0]->f160);
    }
    if (net_object_context[0]->f168 != 0) {
        dme_heap_free(&net_object_context[0]->f168);
    }
    if (net_object_context[0]->f16C != 0) {
        for (n = 0; n < net_object_context[0]->nF8; n++) {
            if (net_object_context[0]->f16C[n].a != 0) {
                dme_heap_free(&net_object_context[0]->f16C[n].a);
            }
            if (net_object_context[0]->f16C[n].b != 0) {
                dme_heap_free(&net_object_context[0]->f16C[n].b);
            }
        }
        dme_heap_free((s32 *)&net_object_context[0]->f16C);
    }
    if (net_object_context[0]->f17C != 0) {
        dme_heap_free(&net_object_context[0]->f17C);
    }
    if (net_object_context[0]->f164 != 0) {
        dme_heap_free(&net_object_context[0]->f164);
    }
    if (net_object_context[0]->f170 != 0) {
        dme_heap_free(&net_object_context[0]->f170);
    }
    if (net_object_context[0]->f174 != 0) {
        dme_heap_free(&net_object_context[0]->f174);
    }
    if (net_object_context[0]->f178 != 0) {
        dme_heap_free(&net_object_context[0]->f178);
    }
    return 0;
}
