/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_001AD42C;
extern s32 D_001AD428;
extern int func_0012C888(s32, s32, s32, s32 *);
extern int func_0012CA90(s32);

int func_01E9A590__pal(s32 flags)
{
    s32 x = 0;
    if (!(flags & 2)) {
        if (D_001AD42C != 0) {
            if (func_0012C888(D_001AD428, 0, 0, &x) >= 0) {
                x = func_0012CA90(D_001AD428);
                if (x >= 0) {
                    D_001AD42C = 0;
                    x = 0;
                }
            }
        }
    }
    return x;
}
