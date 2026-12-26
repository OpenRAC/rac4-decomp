#include "common.h"
#include "names/net.h"

s32 dme_expire_assemblies();                                  /* extern */

/* Expires stale reassembly slots; the update loop's last step. */
s32 dme_run_assembly_expiry(void) {
    return dme_expire_assemblies();
}
