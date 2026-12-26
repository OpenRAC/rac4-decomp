/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Blk {
    s32 buffer;
    char pad4[0xC];
    char first_name[0x100];
    char second_name[0x70];
} Blk;

extern char *libc_strncpy(char *, char *, s32);
extern void dcache_invalidate_range(void *, s32);
extern void kprintf(char *fmt, ...);
extern s32 sce_sif_call_rpc();
extern char net_config_log_prefix_format[];
extern char str_rpc_service_not_running[];
extern char str_returned[];
extern char str_dma_address_0x_not_byte_aligned[];
extern char str_ez_net_cnf_get_properties[];
extern Blk net_config_combinations[];
extern char net_config_rpc_client_short[];
extern s32 net_config_ready_short[];

// Validates a 64-byte aligned buffer, records the buffer and two names in the shared block and starts the request.
s32 net_config_get_properties(char *name0, char *name1, s32 buf) {
    Blk *b = net_config_combinations;

    if (net_config_ready_short[0] == 0) {
        kprintf(net_config_log_prefix_format, str_ez_net_cnf_get_properties);
        kprintf(str_rpc_service_not_running);
        return -1;
    }
    if (buf & 0x3F) {
        kprintf(net_config_log_prefix_format, str_ez_net_cnf_get_properties);
        kprintf(str_dma_address_0x_not_byte_aligned, buf, 0x40);
        return -0x16;
    }
    dcache_invalidate_range((void *)buf, buf + 0x133F);
    b->buffer = buf;
    libc_strncpy(b->first_name, name0, 0xFF);
    libc_strncpy(b->second_name, name1, 0x6F);
    sce_sif_call_rpc(net_config_rpc_client_short, 2, 0, b, 0x180, b, 4, 0, 0);
    kprintf(net_config_log_prefix_format, str_ez_net_cnf_get_properties);
    kprintf(str_returned, b->buffer);
    return b->buffer;
}
