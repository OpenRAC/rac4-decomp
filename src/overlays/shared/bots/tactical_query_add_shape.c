#include "common.h"
#include "names/levels.h"
s32 tactical_query_add_circle(f32, f32, f32);               /* extern */
s32 tactical_query_add_rect(f32, f32, f32, f32);          /* extern */

/* Adds the cells covered by a circle or rectangle shape to a query. Returns 1 when there is
   nothing to do. */
s32 tactical_query_add_shape(s32 query, void *shape) {
    u8 kind;

    if ((shape != NULL) && (query != 0)) {
        kind = (*(u8 *)((u8 *)(shape) + 0x1C));
        switch (kind) {                          /* irregular */
        case 1:
            return tactical_query_add_circle((*(f32 *)((u8 *)(shape) + 0)), (*(f32 *)((u8 *)(shape) + 4)), (*(f32 *)((u8 *)(shape) + 8)));
        case 2:
            return tactical_query_add_rect((*(f32 *)((u8 *)(shape) + 0)), (*(f32 *)((u8 *)(shape) + 8)), (*(f32 *)((u8 *)(shape) + 4)), (*(f32 *)((u8 *)(shape) + 0xC)));
        default:
            return 1;
        }
    } else {
        return 1;
    }
}
