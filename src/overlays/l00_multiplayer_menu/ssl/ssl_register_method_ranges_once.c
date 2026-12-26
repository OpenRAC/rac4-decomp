#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 range_table_register_all(void *);
extern s32 ssl_method_ranges_pending_view[];
extern s32 ssl_method_range_table_view[];
#define D_0049E954 (D_0049E954_[0])
#define D_004AD138 (D_004AD138_[0])

/* Registers the method range table the first time it is called and returns 0. */
s32 ssl_register_method_ranges_once(void) {
    if (ssl_method_ranges_pending != 0) {
        ssl_method_ranges_pending = 0;
        range_table_register_all(&ssl_method_range_table);
    }
    return 0;
}
