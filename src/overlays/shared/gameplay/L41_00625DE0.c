/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/resident_data.h"

extern void *match_rules;

/* Clear one byte and set the next when the flag is nonzero. */
void func_L41_00625DE0(void)
{
    if (*(u8 *)((u8 *)match_rules + 0x23) != 0) {
        *(s8 *)((u8 *)match_rules + 0x1B) = 0;
        *(s8 *)((u8 *)match_rules + 0x1C) = 1;
    }
}
