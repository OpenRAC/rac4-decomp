#include "common.h"
#include "names/net.h"

/* Counts the connected clients among the 256 slots into count. Returns 0, or 0x17 for a null
   argument. */
s32 dme_count_clients(s32 *count, void **clients) {
    s32 status;
    u32 i;
    void **var_a1;
    void *client;

    var_a1 = clients;
    i = 0;
    status = 0x17;
    if (count != 0) {
        *count = 0;
        if (var_a1 != 0) {
            do {
                client = *var_a1;
                var_a1++;
                if ((client != 0) && (*(s32 *)((char *)client + 0x20) != 0)) {
                    *count += 1;
                }
                i += 1;
            } while (i < 0x100);
            status = 0;
        }
    }
    return status;
}
