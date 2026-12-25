/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"


typedef struct NetVtblObj {
    void (**vtbl)(void *);
} NetVtblObj;

extern s32 web_get_heap(void);
extern NetVtblObj *func_01EE9D40(s32, s32);
extern void func_01EE9D90(NetVtblObj *, s32, s32);
extern NetVtblObj *func_01EE506C(s32, s32);
extern void func_01EE5104(NetVtblObj *, s32, s32);

extern NetVtblObj *web_http_connection;
extern NetVtblObj *web_https_connection;

/* Creates the plain and the secure HTTP connection objects on first use and calls their method
   9. */
void func_01EEF8F4(void) {
    s32 s1 = web_get_heap();

    if (web_http_connection == 0) {
        NetVtblObj *s0 = (NetVtblObj *)func_01EE9D40(0x8AC4, s1);
        func_01EE9D90(s0, s1, 1);
        web_http_connection = s0;
        ((void (*)(void *))s0->vtbl[9])(s0);
    }
    if (web_https_connection == 0) {
        NetVtblObj *s0 = (NetVtblObj *)func_01EE506C(0x9B00, s1);
        func_01EE5104(s0, s1, 1);
        web_https_connection = s0;
        ((void (*)(void *))s0->vtbl[9])(s0);
    }
}
