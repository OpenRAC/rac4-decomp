/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BFBC0 (src/levels/39_multiplayer_menu/L39_004BF3A0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

 

/* OpenSSL's ssl23_get_cipher_by_char: func_L00_004FE268 is ssl3_num_ciphers, func_L00_004FEA10
   ssl3_get_cipher_by_char, func_L00_004FDBC8 ssl2_get_cipher_by_char */
typedef struct C_004BFBC0 {
    s32 valid;
    const char *name;
    unsigned long id;
    u8 pad10[0x30 - 0x10];
} C_004BFBC0;
extern u32 func_L00_004FE268(void);
extern C_004BFBC0 *func_L00_004FEA10(const u8 *);
extern C_004BFBC0 *func_L00_004FDBC8(const u8 *);

C_004BFBC0 *func_L00_004FB9C0(const u8 *p) {
    C_004BFBC0 c, *cp;
    unsigned long id;
    s32 n;

    n = func_L00_004FE268();
    id = 0x03000000 | ((unsigned long)p[0] << 16) | ((unsigned long)p[1] << 8) | (unsigned long)p[2];
    c.id = id;
    cp = func_L00_004FEA10(p);
    if (cp == 0) {
        cp = func_L00_004FDBC8(p);
    }
    return cp;
}
