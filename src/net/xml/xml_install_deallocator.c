/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 xml_free_func;

/* Stores the free function used by the XML library. */
void xml_install_deallocator(s32 func) {
    xml_free_func = func;
}
