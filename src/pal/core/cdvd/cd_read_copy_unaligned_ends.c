/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 firstSize;
    s32 lastSize;
    u8 *first;
    u8 *last;
    u8 head[64];
    u8 tail[64];
} Edges;

extern s32 cd_running_ncmd;
extern void cd_ncmd_callback(s32 *);

/* Copy both ends of a read through the uncached and cached aliases. */
void cd_read_copy_unaligned_ends(void *argument)
{
    Edges *edges = (Edges *)((u32)argument | 0x20000000);
    s32 i;

    if (edges->firstSize > 0) {
        u8 *dst = edges->first;
        u8 *uncached = (u8 *)((u32)dst | 0x20000000);
        for (i = 0; i < edges->firstSize; i++) {
            u8 byte = edges->head[i];
            uncached[i] = byte;
            dst[i] = byte;
        }
    }
    if (edges->lastSize > 0) {
        u8 *dst = edges->last;
        u8 *uncached = (u8 *)((u32)dst | 0x20000000);
        for (i = 0; i < edges->lastSize; i++) {
            u8 byte = edges->tail[i];
            uncached[i] = byte;
            dst[i] = byte;
        }
    }
    cd_ncmd_callback(&cd_running_ncmd);
}
