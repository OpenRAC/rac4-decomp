#include "common.h"
#include "names/net.h"

/* Returns the number of records. */
u16 net_record_get_count(void *record) {
    return *(u16 *)((u8 *)record + 8);
}
