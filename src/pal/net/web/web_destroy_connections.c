/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x8];
    void (*destroy)(Obj *, s32);
} WebConnectionVtable;
struct Obj {
    WebConnectionVtable *vt;
};
extern void *urischeme_mgr_get_instance(void);
extern void urischeme_mgr_release_handlers(void *);
extern s32 web_get_heap(void);
extern Obj *web_http_connection;
extern Obj *web_https_connection;

/* Destroys the two singleton objects through their deleting virtual at 0x8 and clears them. */
void web_destroy_connections(void) {
    urischeme_mgr_release_handlers(urischeme_mgr_get_instance());
    if (web_http_connection != 0) {
        web_get_heap();
        if (web_http_connection != 0) {
            web_http_connection->vt->destroy(web_http_connection, 3);
        }
        web_http_connection = 0;
    }
    if (web_https_connection != 0) {
        web_get_heap();
        if (web_https_connection != 0) {
            web_https_connection->vt->destroy(web_https_connection, 3);
        }
        web_https_connection = 0;
    }
}
