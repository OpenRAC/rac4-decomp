#include "common.h"
#include "names/net.h"

void dme_expire_assemblies();                                  /* extern */

/* Expires stale reassembly slots; the update loop's last step. */
void func_01EAAE98(void) {
    dme_expire_assemblies();
}
