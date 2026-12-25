/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 *dme_runtime;

/* Returns the application id held at the start of the runtime record. */
s32 dme_application_id(void) {
    return *dme_runtime;
}
