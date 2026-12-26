/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"


typedef struct NetVtblObj {
    void (**vtbl)(void *);
} NetVtblObj;

extern s32 web_get_heap(void);
extern NetVtblObj *http_heap_alloc(s32, s32);
extern void http_connection_init(NetVtblObj *, s32, s32);
extern NetVtblObj *https_heap_alloc_checked(s32, s32);
extern void https_connection_init(NetVtblObj *, s32, s32);

extern NetVtblObj *web_http_connection;
extern NetVtblObj *web_https_connection;

/* Creates the plain and the secure HTTP connection objects on first use and calls their method
   9. */
void web_create_connections(void) {
    s32 s1 = web_get_heap();

    if (web_http_connection == 0) {
        NetVtblObj *s0 = (NetVtblObj *)http_heap_alloc(0x8AC4, s1);
        http_connection_init(s0, s1, 1);
        web_http_connection = s0;
        ((void (*)(void *))s0->vtbl[9])(s0);
    }
    if (web_https_connection == 0) {
        NetVtblObj *s0 = (NetVtblObj *)https_heap_alloc_checked(0x9B00, s1);
        https_connection_init(s0, s1, 1);
        web_https_connection = s0;
        ((void (*)(void *))s0->vtbl[9])(s0);
    }
}
