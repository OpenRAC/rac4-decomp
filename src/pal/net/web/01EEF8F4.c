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
extern Obj *func_01EE9D40(s32, s32);
extern void func_01EE9D90(Obj *, s32, s32);
extern Obj *func_01EE506C(s32, s32);
extern void func_01EE5104(Obj *, s32, s32);
extern Obj *web_http_connection;
extern Obj *web_https_connection;

/* Creates the two singleton objects on first use and calls the virtual at 0x24 of each. */
void func_01EEF8F4__pal(void) {
    s32 heap;
    Obj *o;

    heap = web_get_heap();
    if (web_http_connection == 0) {
        o = func_01EE9D40(0x8AC4, heap);
        func_01EE9D90(o, heap, 1);
        web_http_connection = o;
        o->vt->f24(o);
    }
    if (web_https_connection == 0) {
        o = func_01EE506C(0x9B00, heap);
        func_01EE5104(o, heap, 1);
        web_https_connection = o;
        o->vt->f24(o);
    }
}
