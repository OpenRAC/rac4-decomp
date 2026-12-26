/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u64 v; } __attribute__((packed)) U64P;
extern s32 rt_socket_update();
extern void web_set_error(s32 arg0);
extern void *dns_cache_get_instance(void);
extern s32 dns_cache_add_from_lookup();
extern s32 D_0016E554[];
extern s32 net_id_lookup_done_flag_short[];

/* When the started lookup has finished successfully, copies the 8-byte id into the output and
   adds it to the name cache. Returns 1 on success; a failed lookup asks for module 0x24. */
s32 net_id_lookup_finish(u8 *request, s32 **out)
{
    u8 *dest = (u8 *)*out;

    if (rt_socket_update() == 0) {
        if (net_id_lookup_done_flag_short[0] == 1) {
            if (D_0016E554[0] == 0) {
                dest += 8;
                *(U64P *)dest = *(U64P *)((u8 *)D_0016E554 - 0x84);
                dns_cache_add_from_lookup(dns_cache_get_instance(), request + 0x38, dest);
                return 1;
            }
            web_set_error(0x24);
        }
    }
    return 0;
}
