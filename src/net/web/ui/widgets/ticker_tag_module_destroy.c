/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *ticker_tag_factory_instance;
/* Destroys the factory of the 0xC8-byte widget if it exists. */
void ticker_tag_module_destroy(void) {
    if (ticker_tag_factory_instance != NULL) {
        ticker_tag_factory_instance->vt->destroy(ticker_tag_factory_instance, 3);
        ticker_tag_factory_instance = NULL;
    }
}
