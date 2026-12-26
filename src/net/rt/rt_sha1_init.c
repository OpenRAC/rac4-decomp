/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x54];
    s32 byte_order;
    u8 pad58[0x8];
} Sha1State;
extern void rt_sha1_select_order(s32 *);
extern Sha1State rt_sha1_initial_context;

/* Copies the 0x60-byte default record, then updates its flag at 0x54. */
void rt_sha1_init(Sha1State *a0) {
    *a0 = rt_sha1_initial_context;
    rt_sha1_select_order(&a0->byte_order);
}
