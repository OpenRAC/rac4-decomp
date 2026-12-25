/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C23A0 (src/levels/39_multiplayer_menu/L39_004C1F40.c, GPL-3.0), the same code in both games. */

extern void func_L00_00519490(void *, s32);
typedef struct A_004C23A0 { u8 _00[0xF8]; s32 first_digest; s32 second_digest; } A_004C23A0;
typedef struct B_004C23A0 { u8 _00[0x104]; s32 f104; s32 f108; } B_004C23A0;
typedef struct Type1 { u8 _00[0x54]; A_004C23A0 *pA; u8 _58[0xDC - 0x58]; B_004C23A0 *pB; } Type1;
/* Initializes the two running handshake digests with the context's digest types. Returns 0 if
   either fails. */
s32 ssl3_init_finished_hashes(Type1 *ssl) {
    if (((s32 (*)(s32, s32))func_L00_00519490)(ssl->pA->first_digest, ssl->pB->f104) == 0) {
        return 0;
    }
    return ((s32 (*)(s32, s32))func_L00_00519490)(ssl->pA->second_digest, ssl->pB->f108) != 0;
}
