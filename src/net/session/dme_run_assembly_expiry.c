#include "common.h"
#include "names/net.h"

void dme_expire_assemblies();                                  /* extern */

/* Expires stale reassembly slots; the update loop's last step. */
void dme_run_assembly_expiry(void) {
    dme_expire_assemblies();
}
