/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Item Item;
typedef struct { char _p0[0xC]; void (*release)(Item *); } ItemVT;
struct Item { ItemVT *vt; };
extern s32 ui_factory_registry;
extern s32 ui_factory_registry_free(s32);

/* Releases the 128 objects of the table, then frees the shared block. */
void ui_factory_registry_destroy(Item **tab) {
    s32 i;
    for (i = 0; i < 128; i++) {
        if (tab[i] != 0) {
            tab[i]->vt->release(tab[i]);
            tab[i] = 0;
        }
    }
    if (ui_factory_registry != 0) {
        ui_factory_registry_free(ui_factory_registry);
        ui_factory_registry = 0;
    }
}
