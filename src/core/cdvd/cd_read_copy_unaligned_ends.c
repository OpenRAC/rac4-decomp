/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 count1;
    s32 count2;
    u8 *dst1;
    u8 *dst2;
    u8 src1[0x40];
    u8 src2[0x40];
} UnalignedEnds;
extern int cd_running_ncmd;
extern void cd_ncmd_callback(s32 *);

/* Copy the unaligned head and tail bytes of a read from the packet arg to their
 * destinations, through the uncached mirror and the cache, then signal `cd_running_ncmd`. */
void cd_read_copy_unaligned_ends(void *arg)
{
    UnalignedEnds *p;
    u8 *d;
    u8 *uc;
    s32 i;

    p = (UnalignedEnds *)((u32)arg | 0x20000000);
    if (p->count1 > 0) {
        uc = (u8 *)((u32)p->dst1 | 0x20000000);
        d = p->dst1;
        for (i = 0; i < p->count1; i++) {
            d[i] = uc[i] = p->src1[i];
        }
    }
    if (p->count2 > 0) {
        uc = (u8 *)((u32)p->dst2 | 0x20000000);
        d = p->dst2;
        for (i = 0; i < p->count2; i++) {
            d[i] = uc[i] = p->src2[i];
        }
    }
    cd_ncmd_callback(&cd_running_ncmd);
}
