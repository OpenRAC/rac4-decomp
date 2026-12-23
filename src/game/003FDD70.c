/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5750 (src/levels/39_multiplayer_menu/L39_004F5750.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern void func_003FEC08(void *, void *);
extern void func_003FEC70(void *schedule, void *key);

/* Builds a three-key DES (EDE) key schedule of 0x180 bytes for decryption from a 24-byte key: the last key part goes first. Calls func_003FEC08 for the first and last 8 bytes and func_003FEC70 for the middle one. Returns 0.
 * Parameters: p is the schedule, q the key. */
s32 func_003FDD70(u8 *schedule, u8 *key) {
    func_003FEC08(schedule + 0x100, key);
    func_003FEC70(schedule + 0x80, key + 8);
    func_003FEC08(schedule, key + 0x10);
    return 0;
}
