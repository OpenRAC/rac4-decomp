/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x24];
    s32 f24;
    char _p28[0x50];
    s32 f78;
    s32 f7C;
};

void assert_fail(void *, s32);
extern Type1 *web_manager;
extern s32 D_0019C400[];

/* Returns the interface pointer at 0x7C or 0x78 (chosen by the field at 0x24) of the web
   manager, asserting that it is set. */
s32 func_01EEE1FC(void) {
    s32 ret = 0;
    if (web_manager != NULL) {
        if (web_manager->f24 != 0) {
            if (web_manager->f7C == 0) {
                assert_fail(D_0019C400, 0x83);
            }
            ret = web_manager->f7C;
        } else {
            if (web_manager->f78 == 0) {
                assert_fail(D_0019C400, 0x88);
            }
            ret = web_manager->f78;
        }
    }
    return ret;
}
