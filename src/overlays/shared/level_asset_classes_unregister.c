#include "common.h"
#include "names/levels.h"

extern void func_L00_005D2000(void);
s32 D_0021EA00 = 0;

// Run the action once per pending count, decrementing it to zero.
void level_asset_classes_unregister(void) {
    while (D_0021EA00 > 0) {
        func_L00_005D2000();
        D_0021EA00--;
    }
}
