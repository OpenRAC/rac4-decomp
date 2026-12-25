#include "common.h"
#include "pal/menu_labels.h"

extern const char *D_L00_004EE5B8[];
extern const char D_L00_00221728[];
extern void func_L00_00764250(void);

/* Load the cached menu label or the fallback text. */
const char *func_L00_00764330(s32 identifier)
{
    const char *label;

    if (D_L00_004EE5B8[0] == 0) {
        func_L00_00764250();
    }

    switch (identifier) {
#define LOAD_LABEL(identifier, index) case identifier: label = D_L00_004EE5B8[index]; break;
        PAL_MENU_LABELS(LOAD_LABEL)
#undef LOAD_LABEL
    default:
        label = D_L00_00221728;
        break;
    }
    return label;
}
