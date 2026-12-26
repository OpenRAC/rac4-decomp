/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct LogoutTagFactory LogoutTagFactory;
typedef struct { char _p0[8]; void (*destroy)(LogoutTagFactory *, s32); } LogoutTagFactoryMethods;
struct LogoutTagFactory { LogoutTagFactoryMethods *vt; };
extern LogoutTagFactory *logout_tag_factory_instance;
/* Destroys the single object held in `logout_tag_factory_instance`, if any, and clears the pointer. */
void logout_tag_module_destroy(void) {
    if (logout_tag_factory_instance != NULL) {
        logout_tag_factory_instance->vt->destroy(logout_tag_factory_instance, 3);
        logout_tag_factory_instance = NULL;
    }
}
