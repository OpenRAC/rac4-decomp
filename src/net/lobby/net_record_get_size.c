#include "common.h"
#include "names/net.h"

/* Returns the total size of the record block. */
u16 net_record_get_size(void *record) {
    return *(u16 *)((u8 *)record + 10);
}
