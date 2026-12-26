/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct HostOptions HostOptions;
struct HostOptions {
    s32 version;
    char _p4[0x28];
    s32 max_clients;
    char _p30[0x78];
    s32 on_data;
    s32 data_user;
    s32 use_id_table;
    s32 fB4;
    s32 fB8;
    s32 fBC;
};

s32 libc_memset(void *, s32, s32);
s32 dme_default_voice_config(void *);

/* Clears the 0xC0-byte host options and fills the defaults: capacity 8, both buffer sizes
   0x2000, default voice settings and version 1. Returns 0x17 for a null pointer. */
s32 dme_default_host_options(HostOptions *options) {
    if (options == NULL) {
        return 0x17;
    }
    libc_memset(options, 0, 0xC0);
    options->max_clients = 8;
    options->on_data = 0;
    options->data_user = 0;
    options->fB4 = 1;
    options->use_id_table = 0;
    options->fB8 = 0x2000;
    options->fBC = 0x2000;
    dme_default_voice_config((u8 *)options + 0x30);
    options->version = 1;
    return 0;
}
