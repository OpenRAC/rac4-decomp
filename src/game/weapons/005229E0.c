#include "common.h"

extern s32 func_00548B00(void *, u8, u8, s32, s32, s32, s32, void *);
/* Takes a queued message from the hero's inventory for the given type and weapon slot, copying
   it to the output buffer. Returns the message flags, or 0. */
int func_005229E0(char *hero, unsigned char type, int flagged_only, void *out)
{
    return func_00548B00(*(void **)(hero + 0x26E4), type, *(unsigned char *)(hero + 0x2F10), flagged_only, *(unsigned char *)(hero + 0x266D) != 0, *(int *)(hero + 0x2F28), *(int *)(hero + type * 80 + 0x2318), out);
}
