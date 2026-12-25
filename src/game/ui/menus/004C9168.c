/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_0049B148(s32, s32);
s32 func_0049B208(s32);

/* With a nonzero argument calls func_0049B148(0, 4); otherwise calls func_0049B208(0). */
void func_004C9168(void *confirmed) {
    if (confirmed != NULL) {
        func_0049B148(0, 4);
        return;
    }
    func_0049B208(0);
}
