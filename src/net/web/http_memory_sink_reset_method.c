#include "common.h"
#include "names/net.h"

void http_memory_sink_reset();                                  /* extern */

/* Resets the download buffer. */
void http_memory_sink_reset_method(void) {
    http_memory_sink_reset();
}
