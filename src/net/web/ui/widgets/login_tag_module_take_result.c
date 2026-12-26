/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct LoginTagModule LoginTagModule;
struct LoginTagModule {
    char _p0[0x4];
    s32 has_result;
};

s32 assert_fail(void *, s32);
extern s32 login_tag_result_index;
extern s32 str_login_tag_module_cpp;

/* When the flag at +0x4 is set, clears it, returns the index in `login_tag_result_index` through out and
   returns 1; otherwise 0. */
s32 login_tag_module_take_result(LoginTagModule *self, s32 *out_index) {
    if (out_index == NULL) {
        assert_fail(&str_login_tag_module_cpp, 0xB1);
    }
    if (self->has_result != 0) {
        self->has_result = 0;
        *out_index = login_tag_result_index;
        return 1;
    }
    return 0;
}
