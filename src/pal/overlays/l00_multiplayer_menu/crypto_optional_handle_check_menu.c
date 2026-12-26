#include "pal/menu_record_validation.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

// A missing optional node is valid. Translate the validator error for an invalid node.
s32 crypto_optional_handle_check_menu(Node *arg0) {
    s32 result = 0;
    if (arg0 != NULL) {
        result = crypto_handle_validate(arg0) == 0 ? 0 : 0x21B;
    }
    return result;
}
