/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/net.h"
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
extern char D_0019C400[];
extern int func_01EF072C(s32);
extern int func_01EEF164(void *);
extern int func_01EE635C(WebPage *);
extern void *func_01F07C34(void);
extern int func_01F07BCC(void *, int *);
extern Host *func_01EEE45C(void);
extern int func_01EEFD40(WebManager *);
extern void func_01EEF25C(WebManager *);
extern void func_01EEF28C(void *, void *, s32);
extern int func_01F09218(void *);
extern void func_01EEF358(WebManager *, WebPage *);
extern void func_01F04C74(void *, int);
extern void func_01EEF3F8(WebManager *, WebPage *);

/* Runs one frame of the web interface: checks errors, updates both pages, passes finished
   results to the host and draws according to `mode`. */
int func_01EEF414(WebManager *manager, int mode) {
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
        assert_fail(D_0019C400, 0x4E6);
    func_01EF072C(web_get_heap());
    if (func_01EEF164(manager)) {
        pick.e = NULL;
        second_state = func_01EE635C(manager->b);
        first_state = func_01EE635C(manager->a);
        if (!second_state && !first_state) {
            pick.value = 1;
            if (func_01F07BCC(func_01F07C34(), &pick.value)) {
                if ((u32)pick.value >= 2)
                    assert_fail(D_0019C400, 0x508);
                host = func_01EEE45C();
                host->ops[7](host, pick.value);
            }
        }
        if (manager->active)
            func_01EEFD40(manager);
        func_01EEF25C(manager);
        switch (mode) {
        case 0:
            func_01EEF28C(manager, &pick.e, 1);
            if (manager->enabled && pick.e && (!manager->active || func_01F09218(manager->ctx)))
                func_01EEF358(manager, pick.e);
            func_01F04C74(manager->manager, 0);
            if (manager->notify)
                (*manager->listener)[25](manager->listener);
            break;
        case 1:
            func_01EEF28C(manager, &pick.e, 1);
            func_01F04C74(manager->manager, 1);
            if (manager->notify)
                (*manager->listener)[25](manager->listener);
            break;
        case 2:
            if (manager->a->ready)
                pick.e = manager->a;
            else
                pick.e = manager->b->ready ? manager->b : pick.e;
            if (manager->enabled && pick.e && (!manager->active || func_01F09218(manager->ctx)))
                func_01EEF358(manager, pick.e);
            func_01F04C74(manager->manager, 2);
            break;
        }
        if (manager->a)
            func_01EEF3F8(manager, manager->a);
        if (manager->b)
            func_01EEF3F8(manager, manager->b);
    }
    return func_01EF072C(web_get_heap());
}
