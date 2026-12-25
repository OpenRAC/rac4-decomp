#include "pal/menu_record_validation.h"
#include "names/pal/game.h"

// A missing optional node is valid. Translate the validator error for an invalid node.
s32 func_L00_00531310(Node *arg0) {
    s32 result = 0;
    if (arg0 != NULL) {
        result = crypto_handle_validate(arg0) == 0 ? 0 : 0x21B;
    }
    return result;
}
