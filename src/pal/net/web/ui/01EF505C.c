/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0[0x22];
} Type1;

extern Type1 net_lookup_reply;
/* PAL network flag at 0x21DA34, distinct from the US display state. */
extern s32 net_id_lookup_done_flag;

// Copies the 0x88-byte block to `net_lookup_reply` and raises `net_id_lookup_done_flag`.
void func_01EF505C__pal(Type1 *src) {
    net_lookup_reply = *src;
    net_id_lookup_done_flag = 1;
}
