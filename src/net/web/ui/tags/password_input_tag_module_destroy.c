/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct PasswordInputTagModule PasswordInputTagModule;
typedef struct { char _p0[8]; void (*destroy)(PasswordInputTagModule *, s32); } PasswordInputTagModuleMethods;
struct PasswordInputTagModule { PasswordInputTagModuleMethods *vt; };
extern PasswordInputTagModule *password_input_tag_module;
/* Destroys the single password input tag module if it exists. */
void password_input_tag_module_destroy(void) {
    if (password_input_tag_module != NULL) {
        password_input_tag_module->vt->destroy(password_input_tag_module, 3);
        password_input_tag_module = NULL;
    }
}
