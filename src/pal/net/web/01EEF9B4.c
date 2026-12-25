/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x8];
    void (*f8)(Obj *, s32);
} ObjVt;
struct Obj {
    ObjVt *vt;
};
extern void *func_01F07100(void);
extern void func_01F074FC(void *);
extern s32 web_get_heap(void);
extern Obj *web_http_connection;
extern Obj *web_https_connection;

/* Destroys the two singleton objects through their deleting virtual at 0x8 and clears them. */
void func_01EEF9B4__pal(void) {
    func_01F074FC(func_01F07100());
    if (web_http_connection != 0) {
        web_get_heap();
        if (web_http_connection != 0) {
            web_http_connection->vt->f8(web_http_connection, 3);
        }
        web_http_connection = 0;
    }
    if (web_https_connection != 0) {
        web_get_heap();
        if (web_https_connection != 0) {
            web_https_connection->vt->f8(web_https_connection, 3);
        }
        web_https_connection = 0;
    }
}
