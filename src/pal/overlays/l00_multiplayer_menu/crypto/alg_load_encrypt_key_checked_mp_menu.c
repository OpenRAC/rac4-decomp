/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Node Node;
typedef struct Type2 Type2;
typedef struct Type3 Type3;

extern s32 crypto_handle_validate(Node *);
extern s32 crypto_obj_validate(Type2 *);
extern s32 func_L00_00543A08(Node *, Type2 *, Type3 **, s32);
extern s32 func_L00_00543AC8(Node *, Type2 *, Type3 **, s32);

/* Validate both inputs and forward the request when both checks pass. */
s32 alg_load_encrypt_key_checked_mp_menu(Node *arg0, Type2 *arg1, Type3 **arg2, s32 arg3) {
    s32 result = crypto_handle_validate(arg0);

    if (result != 0) {
        return result;
    }

    result = crypto_obj_validate(arg1);
    if (result != 0) {
        return result;
    }

    return func_L00_00543A08(arg0, arg1, arg2, arg3);
}

/* Validate both inputs and forward the request when both checks pass. */
s32 alg_load_decrypt_key_checked_mp_menu(Node *arg0, Type2 *arg1, Type3 **arg2, s32 arg3) {
    s32 result = crypto_handle_validate(arg0);

    if (result != 0) {
        return result;
    }

    result = crypto_obj_validate(arg1);
    if (result != 0) {
        return result;
    }

    return func_L00_00543AC8(arg0, arg1, arg2, arg3);
}
