/* cflags: -fno-strength-reduce */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct {
    u8 b[8];
} Id;

typedef struct {
    char text[0x100];
    Id id;
    void (*done)(void);
} Request;

u8 mp_dns_lookup_pending = 0;
s32 mp_dns_lookup_status = 0xffffffff;
extern s32 mp_dns_looked_up_address;
extern s32 rt_list_dns_servers(Id *list, s32 max, s32 *count);
extern char *libc_strcpy(char *, char *);
extern void libc_strncpy(void *, void *, s32);
extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 rt_dns_lookup_start(Request *request);
extern void net_run_wait_update_callback(void);
extern void mp_dns_lookup_on_done(void);

/* Asks up to two DNS servers in turn for the address of the host text, waiting for each reply; returns 1 and the
   address as text from the first one that answers. */
s32 mp_dns_resolve_host(u8 *name, char *text) {
    Id list[2];
    Request request;
    s32 count;
    s32 found = 0;
    s32 start;
    s32 done;
    s32 elapsed;
    s32 i;
    s32 next;

    if (rt_list_dns_servers(list, 2, &count) == 0) {
        for (i = 0; found == 0 && i < count; i = next) {
            next = i + 1;
            mp_dns_lookup_pending = 1;
            libc_strcpy(request.text, text);
            request.id = *(list + i);
            request.done = mp_dns_lookup_on_done;
            start = func_0012FEB0(timer_get_ticks(), 0x24000);
            if (rt_dns_lookup_start(&request) == 0) {
                done = 0;
                do {
                    net_run_wait_update_callback();
                    elapsed = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start;
                    if (mp_dns_lookup_pending == 0 || elapsed > 0x9C40) {
                        done = 1;
                    }
                } while (done == 0);
                if (mp_dns_lookup_pending == 0 && mp_dns_lookup_status == 0) {
                    libc_strncpy(name, ((u8 *)&mp_dns_looked_up_address), 0x10);
                    found = 1;
                    name[0xF] = 0;
                }
            }
        }
        mp_dns_lookup_pending = 0;
    }
    return found;
}
