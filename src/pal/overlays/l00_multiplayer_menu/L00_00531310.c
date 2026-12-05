#include "pal/menu_record_validation.h"

// A missing optional node is valid. Translate the validator error for an invalid node.
s32 func_L00_00531310(Node *arg0) {
    s32 result = 0;
    if (arg0 != NULL) {
        result = func_003FD5F8(arg0) == 0 ? 0 : 0x21B;
    }
    return result;
}
