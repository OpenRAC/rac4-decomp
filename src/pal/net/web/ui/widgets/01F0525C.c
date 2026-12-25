/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"

typedef struct Menu Menu;
typedef struct { u8 pad00[0x5B10]; s32 state; } Page;
typedef struct { s32 id; void *key; void *value; } Entry;
typedef struct {
    u8 pad00[0x20];
    s32 (*enabled)(Menu *);
    u8 pad24[0x3C];
    s32 (*index)(Menu *);
    u8 pad64[0x30];
    void (*move)(Menu *, s32);
} MenuOps;
struct Menu {
    s32 ready;
    u8 pad04[0x7C];
    void **services;
    u8 pad84[0x2C];
    MenuOps *ops;
    u8 padB4[12];
    Entry *entries[105];
    s32 canOpen;
    u8 pad268[0x1C];
    s32 blocked;
};
typedef struct Logger Logger;
typedef struct {
    u8 pad00[12];
    void (*message)(Logger *, s32, const char *);
} LogOps;
struct Logger { LogOps *ops; };
extern char D_0019E280__pal[], D_0019E2D8__pal[];
extern u32 func_01EED8A4__pal(void *, s32, s32);
extern void func_01EE68FC(Page *, void *, void *);
extern Logger *func_01EEE39C(void);
extern void *func_01EEE12C(void);
extern void func_01EEF814(void *, s32, Menu *);

/* Handle the current menu selection or move the highlight one row. */
s32 func_01F0525C__pal(Menu *menu, Page *page)
{
    void *input = menu->services[1];

    if (!menu->ready)
        assert_fail(D_0019E280__pal, 0x95);
    if (!input)
        assert_fail(D_0019E280__pal, 0x96);
    if (!page)
        assert_fail(D_0019E280__pal, 0x97);
    if (menu->blocked)
        return 1;
    if (!menu->ops->enabled(menu))
        return 1;
    if (menu->canOpen) {
        if (func_01EED8A4__pal(input, 17, 16)) {
            if (!page->state) {
                Entry *entry = menu->entries[menu->ops->index(menu)];
                if (entry->key) {
                    Logger *logger;
                    func_01EE68FC(page, entry->key, entry->value);
                    logger = func_01EEE39C();
                    logger->ops->message(logger, 1, D_0019E2D8__pal);
                }
            }
            return 0;
        }
    } else if (func_01EED8A4__pal(input, 17, 16)) {
        func_01EEF814(func_01EEE12C(), 0, menu);
    }
    if (func_01EED8A4__pal(input, 17, 0))
        menu->ops->move(menu, -1);
    else if (func_01EED8A4__pal(input, 17, 1))
        menu->ops->move(menu, 1);
    else
        func_01EED8A4__pal(input, 17, 25);
    return 1;
}
