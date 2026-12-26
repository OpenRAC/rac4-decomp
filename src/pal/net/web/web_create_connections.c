/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x24];
    void (*f24)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};
extern s32 web_get_heap(void);
extern Obj *http_heap_alloc(s32, s32);
extern void http_connection_init(Obj *, s32, s32);
extern Obj *https_heap_alloc_checked(s32, s32);
extern void https_connection_init(Obj *, s32, s32);
extern Obj *web_http_connection;
extern Obj *web_https_connection;

/* Creates the two singleton objects on first use and calls the virtual at 0x24 of each. */
void web_create_connections(void) {
    s32 heap;
    Obj *o;

    heap = web_get_heap();
    if (web_http_connection == 0) {
        o = http_heap_alloc(0x8AC4, heap);
        http_connection_init(o, heap, 1);
        web_http_connection = o;
        o->vt->f24(o);
    }
    if (web_https_connection == 0) {
        o = https_heap_alloc_checked(0x9B00, heap);
        https_connection_init(o, heap, 1);
        web_https_connection = o;
        o->vt->f24(o);
    }
}
