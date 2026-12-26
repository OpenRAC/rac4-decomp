/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 b[8]; } NetAddress;
extern s32 rt_resolve_host();
extern s32 rt_address_to_string(u8 *out, NetAddress value);
extern s32 is_decimal_digit(s32 arg0);
extern void *dns_cache_get_instance(void);
extern s32 dns_cache_add(void *, u8 *, u8 *);
extern s32 dns_cache_find(void *, u8 *, u8 *);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_rtcomm_sock_cpp[];

/* Turns a name or numeric string into an 8-byte id, using the name cache or an immediate lookup,
   and stores it in the object at 0x88. Sets *done when done; returns the address of the record
   at 0x80, or 0. */
void *net_id_resolve_cached(u8 *request, u8 *name, s32 name_length, s32 *done) {
    u8 id[8];
    u8 out[0x20];
    NetAddress copy;
    s32 r;

    *done = 0;
    if (name == 0 || name_length == 0) {
        *(s32 *)request = 3;
    }
    if (*(s32 *)request != 0) {
        return 0;
    }
    if (is_decimal_digit(*(s8 *)name) != 0) {
        if (rt_address_parse(id, name) != 0) {
            assert_fail(str_rtcomm_sock_cpp, 0x74);
        }
        *done = 1;
    } else if (dns_cache_find(dns_cache_get_instance(), name, id) != 0) {
        *done = 1;
    } else {
        r = rt_resolve_host(name, id);
        copy = *(NetAddress *)id;
        rt_address_to_string(out, copy);
        if (r != 0) {
            return 0;
        }
        dns_cache_add(dns_cache_get_instance(), name, id);
        *done = 1;
    }
    *(u64 *)(request + 0x88) = *(u64 *)id;
    return request + 0x80;
}
