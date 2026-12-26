#include "common.h"
#include "names/net.h"

/* Stores 1 through the pointer held at offset 0x10 of the object. */
void net_on_disconnect_set_done(void *arg0) {
    *((s32 **)arg0)[4] = 1;
}
