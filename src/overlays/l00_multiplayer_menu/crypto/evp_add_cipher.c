/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
extern s32 func_00540E68(s32);
extern s32 OBJ_NAME_add(s32, s32, s32);
extern s32 obj_nid2sn(s32);
extern s32 obj_nid2ln(s32);
/* Registers a cipher by both its short and long name. Returns 0 on failure. */
s32 evp_add_cipher(s32 cipher) {
    s32 nid = func_00540E68(cipher);
    if (OBJ_NAME_add(obj_nid2sn(nid), 2, cipher) == 0) {
        return 0;
    }
    return OBJ_NAME_add(obj_nid2ln(nid), 2, cipher);
}
