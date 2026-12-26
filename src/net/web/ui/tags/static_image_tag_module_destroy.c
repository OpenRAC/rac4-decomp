/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct StaticImageTagModule StaticImageTagModule;
typedef struct { char _p0[8]; void (*destroy)(StaticImageTagModule *, s32); } StaticImageTagModuleMethods;
struct StaticImageTagModule { StaticImageTagModuleMethods *vt; };
extern StaticImageTagModule *static_image_tag_module;
/* Destroys the single static image tag module if it exists. */
void static_image_tag_module_destroy(void) {
    if (static_image_tag_module != NULL) {
        static_image_tag_module->vt->destroy(static_image_tag_module, 3);
        static_image_tag_module = NULL;
    }
}
