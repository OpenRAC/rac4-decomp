/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SelectTagModule SelectTagModule;
typedef struct { char _p0[8]; void (*destroy)(SelectTagModule *, s32); } SelectTagModuleMethods;
struct SelectTagModule { SelectTagModuleMethods *vt; };
extern SelectTagModule *select_tag_module;
/* Destroys the single select tag module if it exists. */
void select_tag_module_destroy(void) {
    if (select_tag_module != NULL) {
        select_tag_module->vt->destroy(select_tag_module, 3);
        select_tag_module = NULL;
    }
}
