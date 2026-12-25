/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct Type1 Type1;
struct Type1 {
    u8 f0;
    char _p1[0x3];
    s32 f4;
    s32 f8;
};

extern s32 dme_current_thread(s32 *arg0);
extern s32 func_01EAA060(void *object);

/* Drops one hold on the slot if owned by the current id; frees it at zero. */
s32 func_01EA9ED8__pal(Type1 *arg0, s32 *arg1) {
    s32 id;
    s32 ret;

    if (arg0 == NULL) {
        return 2;
    }
    if (arg0->f0 != 1) {
        return 2;
    }
    ret = dme_current_thread(&id);
    if (ret != 0) {
        return ret;
    }
    if (id != arg0->f8) {
        return 0x385;
    }
    if (arg0->f4 == 0) {
        return 0x386;
    }
    arg0->f4--;
    if (arg1 != NULL) {
        *arg1 = arg0->f4;
    }
    if (arg0->f4 == 0) {
        arg0->f8 = 0;
        ret = func_01EAA060(arg0);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
