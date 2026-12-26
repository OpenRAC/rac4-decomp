/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ImageTagModule ImageTagModule;
typedef struct { char _p0[8]; void (*destroy)(ImageTagModule *, s32); } ImageTagModuleMethods;
struct ImageTagModule { ImageTagModuleMethods *vt; };
extern ImageTagModule *image_tag_module;
/* Destroys the single image tag module if it exists. */
void image_tag_module_destroy(void) {
    if (image_tag_module != NULL) {
        image_tag_module->vt->destroy(image_tag_module, 3);
        image_tag_module = NULL;
    }
}
