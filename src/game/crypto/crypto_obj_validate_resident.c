/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7018 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct CryptoObject {
    u8 pad0[0x14];
    u8 state[0x14];
    void *tag;
    struct CryptoObject *self;
} CryptoObject;

extern u8 crypto_obj_signature[];

/* Checks a crypto object made by crypto_obj_new: its self pointer at +0x2C points at itself and its tag at +0x28 is `crypto_obj_signature`. A null pointer passes. Returns 0 if valid, otherwise 0x212. */
s32 crypto_obj_validate_resident(void *obj)
{
    s32 err;

    if (obj == 0) {
        return 0;
    }
    if (((CryptoObject *)obj)->self != obj || ((CryptoObject *)obj)->tag != crypto_obj_signature) {
        err = 0x212;
    } else {
        err = 0;
    }
    return err;
}
