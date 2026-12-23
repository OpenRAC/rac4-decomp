/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F57E8 (src/levels/39_multiplayer_menu/L39_004F57E8.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern void func_003FEC08(void);
extern void func_003FEC70(void *schedule, void *key);

/* Builds a three-key DES (EDE) key schedule of 0x180 bytes for encryption from a 24-byte key: func_003FEC70 for key parts 1 and 3, func_003FEC08 for key part 2. Returns 0.
 * Parameters: s is the schedule, key the 24 key bytes. */
s32 func_003FDE08(u8 *schedule, u8 *key) {
    func_003FEC70(schedule, key);
    ((void (*)(void *, void *))func_003FEC08)(schedule + 0x80, key + 8);
    func_003FEC70(schedule + 0x100, key + 0x10);
    return 0;
}
