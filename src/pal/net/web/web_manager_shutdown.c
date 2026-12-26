/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x20];
    void (*destroy)(Obj *, s32);
} NetDownloadVtable;
struct Obj {
    NetDownloadVtable *vtable;
};

typedef struct {
    u8 pad0[0x84];
    s32 heap;
    u8 pad88[0xA4 - 0x88];
    char *first_page;
    char *second_page;
    Obj *downloader;
    u8 padB0[0x30C4 - 0xB0];
    u8 *string_table;
    u8 *form_fields;
    s32 has_downloader;
    u8 pad30D0[0x30D8 - 0x30D0];
    s32 timer;
} WebManagerSession;

extern void web_page_clear_finished_downloads(char *);
extern void web_page_clear_download_queue(char *);
extern void web_page_clear_request_queue(char *);
extern void web_page_shutdown(void *arg0);
extern s32 web_page_destroy(char *arg0, s32 arg1);
/* Both cleanup calls pass the session in a0. Neither helper uses the incoming value. */
extern void web_destroy_connections(WebManagerSession *);
extern void ui_string_table_free(u8 *p);
extern s32 web_get_heap(void);
extern s32 heap_free(s32 object, s32 pointer_word);
extern void ui_form_fields_free(u8 *p);
extern void net_download_close(s32 arg0, s32 arg1);
extern void *cookie_jar_get_instance(s32 a0);
extern void cookie_jar_destroy(void *);
extern s32 ui_factory_registry_get_instance(void);
struct Item;
extern void ui_factory_registry_destroy(struct Item **);
extern void web_manager_destroy_plugin_manager(WebManagerSession *);
extern void timer_delete(s32 a, s32 b);
extern void assert_fail(char *arg0, s32 arg1);
extern void *web_manager;
extern char str_svbrowser_cpp[];

/* Shuts a session down: closes its links and handlers, releases its buffers, then the module pointer */
void web_manager_shutdown(WebManagerSession *s)
{
    s32 session;

    web_page_clear_finished_downloads(s->first_page);
    web_page_clear_download_queue(s->first_page);
    web_page_clear_request_queue(s->first_page);
    if (s->first_page != NULL) {
        web_page_shutdown(s->first_page);
        if (s->first_page != NULL)
            web_page_destroy(s->first_page, 3);
        s->first_page = NULL;
    }
    if (s->second_page != NULL) {
        web_page_shutdown(s->second_page);
        if (s->second_page != NULL)
            web_page_destroy(s->second_page, 3);
        s->second_page = NULL;
    }
    web_destroy_connections(s);
    ui_string_table_free(s->string_table);
    heap_free(web_get_heap(), (s32)s->string_table);
    if (s->has_downloader != 0) {
        if (s->form_fields != NULL) {
            ui_form_fields_free(s->form_fields);
            heap_free(web_get_heap(), (s32)s->form_fields);
            s->form_fields = NULL;
        }
        net_download_close((s32)s->downloader, 0);
        if (s->downloader != NULL)
            s->downloader->vtable->destroy(s->downloader, 3);
        s->downloader = NULL;
    }
    cookie_jar_destroy(cookie_jar_get_instance(s->heap));
    ui_factory_registry_destroy((struct Item **)ui_factory_registry_get_instance());
    web_manager_destroy_plugin_manager(s);
    if (s->timer != 0)
        timer_delete(s->timer, 3);
    if (web_manager == NULL)
        assert_fail(str_svbrowser_cpp, 0x2C8);
    session = web_get_heap();
    if (session == 0)
        assert_fail(str_svbrowser_cpp, 0x2CA);
    heap_free(session, (s32)web_manager);
    web_manager = NULL;
}
