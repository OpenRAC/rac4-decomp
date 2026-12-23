#include "pal/menu_record_validation.h"

// A missing optional node is valid. Translate the validator error for an invalid node.
s32 func_003FD630__pal(Node *arg0) {
    s32 result = 0;
    if (arg0 != NULL) {
        result = func_003FD5F8(arg0) == 0 ? 0 : 0x21B;
    }
    return result;
}
