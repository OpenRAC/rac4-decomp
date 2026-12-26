#include "common.h"
#include "names/levels.h"
#include "names/net.h"

extern void web_input_interface_destruct(void);
/* Calls `web_input_interface_destruct` and nothing else. */
void mp_web_input_interface_destroy(void) {
    web_input_interface_destruct();
}
