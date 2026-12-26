/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 gs_param[];

/* Returns the address of the GS parameter block (interlace, output mode, field mode and
   version). */
void *sce_gs_get_gparam(void) {
    return gs_param;
}
