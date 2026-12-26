#include "common.h"
#include "names/levels.h"

typedef struct MpIgnoreListInit MpIgnoreListInit;
struct MpIgnoreListInit {
    u8 enabled;
    s32 front_index;
    u8 pending;
    s32 request_time;
    s32 results_time;
    s32 id_count;
    s32 ids;
    u8 f1C;
    char _p1D[0x7];
    u8 f24;
};

/* Initializes the ignore list object's fields and returns it. */
MpIgnoreListInit *mp_ignore_initialize(MpIgnoreListInit *ignore) {
    ignore->enabled = 0;
    ignore->front_index = -1;
    ignore->pending = 0;
    ignore->request_time = -1;
    ignore->results_time = -1;
    ignore->id_count = 0;
    ignore->ids = 0;
    ignore->f1C = 0;
    ignore->f24 = 0;
    return ignore;
}
