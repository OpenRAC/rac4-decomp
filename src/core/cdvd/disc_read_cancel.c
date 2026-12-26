#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 disc_read_is_busy(void);
extern void disc_read_update(f32);
extern s32 disc_read_request_short_view[];

/* Calls `disc_read_is_busy`; when it returns nonzero, sets bit 2 of the word at `disc_read_request_short`+8 and calls `disc_read_update` with 0.0. */
void disc_read_cancel(void) {
    s32 *g;

    if (disc_read_is_busy() != 0) {
        g = disc_read_request_short_view;
        g[2] = g[2] | 4;
        disc_read_update(0.0f);
    }
}
