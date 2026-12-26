/* cflags: -Wuninitialized */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u32 first_player_pad;

/* Mask the word at offset 0x1B4 with the low 16 bits of the third argument. */
unsigned long mp_pad_buttons_test(long a1, long a2, unsigned short mask)
{
    return *(int *)(first_player_pad + 436) & (unsigned long)mask;
}
