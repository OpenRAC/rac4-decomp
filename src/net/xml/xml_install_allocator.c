/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 xml_allocate_callback;

/* Stores a global hook at `xml_allocate_callback`, probably the XML library's allocation function. */
void xml_install_allocator(s32 func) {
    xml_allocate_callback = func;
}
