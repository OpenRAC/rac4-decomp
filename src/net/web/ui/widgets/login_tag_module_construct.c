/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct LoginTagModule LoginTagModule;
struct LoginTagModule {
    s32 vtable;
    s32 has_result;
};

extern s32 login_tag_module_vtable_view[];
#define D_00170E78 (D_00170E78_[0])

/* Clears +0x4 and sets the virtual table `login_tag_module_vtable`. */
void login_tag_module_construct(LoginTagModule *self) {
    self->has_result = 0;
    self->vtable = &login_tag_module_vtable;
}
