/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern void des_crypt_block();

/* Runs a block through three DES passes with the three schedules at dst, dst + 0x80 and dst +
   0x100 (triple DES). */
void des3_crypt_block(u8 *schedules, s32 arg)
{
    des_crypt_block(schedules, arg);
    des_crypt_block(schedules + 0x80, arg, arg);
    des_crypt_block(schedules + 0x100, arg, arg);
}
