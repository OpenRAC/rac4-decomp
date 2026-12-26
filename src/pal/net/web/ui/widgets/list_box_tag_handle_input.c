/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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
extern char str_list_box_tag_cpp[], list_box_tag_empty_text[];
extern u32 web_input_get_action(void *, s32, s32);
extern void web_page_open_address(Page *, void *, void *);
extern Logger *web_get_sound(void);
extern void *web_get_manager(void);
extern void web_manager_dispatch_event(void *, s32, Menu *);

/* Handle the current menu selection or move the highlight one row. */
s32 list_box_tag_handle_input(Menu *menu, Page *page)
{
    void *input = menu->services[1];

    if (!menu->ready)
        assert_fail(str_list_box_tag_cpp, 0x95);
    if (!input)
        assert_fail(str_list_box_tag_cpp, 0x96);
    if (!page)
        assert_fail(str_list_box_tag_cpp, 0x97);
    if (menu->blocked)
        return 1;
    if (!menu->ops->enabled(menu))
        return 1;
    if (menu->canOpen) {
        if (web_input_get_action(input, 17, 16)) {
            if (!page->state) {
                Entry *entry = menu->entries[menu->ops->index(menu)];
                if (entry->key) {
                    Logger *logger;
                    web_page_open_address(page, entry->key, entry->value);
                    logger = web_get_sound();
                    logger->ops->message(logger, 1, list_box_tag_empty_text);
                }
            }
            return 0;
        }
    } else if (web_input_get_action(input, 17, 16)) {
        web_manager_dispatch_event(web_get_manager(), 0, menu);
    }
    if (web_input_get_action(input, 17, 0))
        menu->ops->move(menu, -1);
    else if (web_input_get_action(input, 17, 1))
        menu->ops->move(menu, 1);
    else
        web_input_get_action(input, 17, 25);
    return 1;
}
