/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "net_address.h"
#include "network_diagnostic.h"
#include "network_string.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u64 v;
} __attribute__((packed)) U64P;

typedef struct {
    s32 f0[0x22];
} NameLookupReply;

typedef struct {
    s32 status;
    u8 pad4[0x34];
    char host_name[0x48];
    u8 f80[8];
    u64 f88;
} NameLookupRequest;

typedef struct {
    char host_name[0x100];
    u64 f100;
    void (*on_reply)(NameLookupReply *);
} NameLookupQuery;

extern void *libc_memset(void *, s32, u32);
extern s32 rt_socket_update(void);
extern s32 rt_dns_lookup_start(NameLookupQuery *);
/* The PAL thunk forwards a0 through a2 to the callback in slot 0x68. */
extern s32 rt_list_dns_servers(void *out, s32 count, s32 *used);
extern s32 web_char_is_ascii_letter(u32 x);
extern void net_lookup_on_reply(NameLookupReply *src);
extern void *dns_cache_get_instance(void);
extern s32 dns_cache_find(char *arg0, const void *arg1, U64P *arg2);
extern char str_rtcomm_sock_cpp[];
extern NameLookupReply net_lookup_reply;
/* PAL network flag at 0x21DA34, distinct from the US display state. */
extern s32 net_id_lookup_done_flag;

/* Gets the 8-byte id of a name, from a numeric string or the name cache, and stores it at +0x88;
   otherwise starts a lookup that replies to net_lookup_on_reply. Returns the record at +0x80, or
   0 on an error state or a failed request. */
u8 *net_id_lookup_start(NameLookupRequest *request, char *name, s32 name_length, s32 *done) {
    U64P id;
    NameLookupQuery query;
    U64P server;
    s32 ok;
    s32 is_alpha;

    if (name == NULL || name_length == 0) {
        request->status = 3;
    }
    if (request->status != 0) {
        return NULL;
    }
    id.v = 0;
    is_alpha = web_char_is_ascii_letter(name[0]);
    if (is_alpha == 0) {
        if (rt_address_parse(&id, name) != 0) {
            assert_fail(str_rtcomm_sock_cpp, 0xE9);
        }
    }
    if (is_alpha == 0 || dns_cache_find(dns_cache_get_instance(), name, &id) != 0) {
        *done = 1;
        request->f88 = id.v;
    } else {
        web_copy_string(query.host_name, name, 0x100);
        query.on_reply = net_lookup_on_reply;
        net_id_lookup_done_flag = 0;
        libc_memset(&net_lookup_reply, 0, 0x88);
        ok = 0;
        if (rt_list_dns_servers(&server, 1, &ok) != 0) {
            assert_fail(str_rtcomm_sock_cpp, 0x106);
        }
        if (ok != 0) {
            query.f100 = server.v;
            web_copy_string(request->host_name, name, 0x41);
            if (rt_dns_lookup_start(&query) != 0) {
                return NULL;
            }
        }
        rt_socket_update();
    }
    return request->f80;
}
