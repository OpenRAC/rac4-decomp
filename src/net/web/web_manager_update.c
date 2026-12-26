/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct {
    u8 pad[0x3A30];
    int ready;
} WebPage;
typedef struct {
    u8 pad[0x18];
    int enabled;
    u8 gap[8];
    int notify;
    u8 gap2[0x54];
    void (***listener)(void *);
    u8 gap3[0x24];
    WebPage *a, *b;
    void *ctx;
    u8 gap4[0x301C];
    int active;
    void *manager;
} WebManager;
typedef struct {
    u8 pad[16];
    void (**ops)(void *, int);
} Host;
extern int web_get_error(void);
extern char str_svbrowser_cpp[];
extern int func_01EF072C(s32);
extern int web_manager_is_active(void *);
extern int web_page_update(WebPage *);
extern void *login_tag_module_get(void);
extern int login_tag_module_take_result(void *, int *);
extern Host *web_get_host(void);
extern int web_manager_update_downloads(WebManager *);
extern void web_manager_step_page_loads(WebManager *);
extern void web_manager_draw(void *, void *, s32);
extern int net_download_allows_navigation(void *);
extern void web_manager_update_page(WebManager *, WebPage *);
extern void web_plugin_manager_update(void *, int);
extern void web_manager_update_page_elements(WebManager *, WebPage *);

/* Runs one frame of the web interface: checks errors, updates both pages, passes finished
   results to the host and draws according to `mode`. */
int web_manager_update(WebManager *manager, int mode) {
    struct {
        WebPage *e;
        int value;
    } pick;
    int first_state, second_state, r;
    Host *host;
    r = web_get_error();
    if (r)
        return r;
    if (!manager->a || !manager->b)
        assert_fail(str_svbrowser_cpp, 0x4E6);
    func_01EF072C(web_get_heap());
    if (web_manager_is_active(manager)) {
        pick.e = NULL;
        second_state = web_page_update(manager->b);
        first_state = web_page_update(manager->a);
        if (!second_state && !first_state) {
            pick.value = 1;
            if (login_tag_module_take_result(login_tag_module_get(), &pick.value)) {
                if ((u32)pick.value >= 2)
                    assert_fail(str_svbrowser_cpp, 0x508);
                host = web_get_host();
                host->ops[7](host, pick.value);
            }
        }
        if (manager->active)
            web_manager_update_downloads(manager);
        web_manager_step_page_loads(manager);
        switch (mode) {
        case 0:
            web_manager_draw(manager, &pick.e, 1);
            if (manager->enabled && pick.e && (!manager->active || net_download_allows_navigation(manager->ctx)))
                web_manager_update_page(manager, pick.e);
            web_plugin_manager_update(manager->manager, 0);
            if (manager->notify)
                (*manager->listener)[25](manager->listener);
            break;
        case 1:
            web_manager_draw(manager, &pick.e, 1);
            web_plugin_manager_update(manager->manager, 1);
            if (manager->notify)
                (*manager->listener)[25](manager->listener);
            break;
        case 2:
            if (manager->a->ready)
                pick.e = manager->a;
            else
                pick.e = manager->b->ready ? manager->b : pick.e;
            if (manager->enabled && pick.e && (!manager->active || net_download_allows_navigation(manager->ctx)))
                web_manager_update_page(manager, pick.e);
            web_plugin_manager_update(manager->manager, 2);
            break;
        }
        if (manager->a)
            web_manager_update_page_elements(manager, manager->a);
        if (manager->b)
            web_manager_update_page_elements(manager, manager->b);
    }
    return func_01EF072C(web_get_heap());
}
