#include "net_address.h"

typedef struct {
    u8 f00[0x64];
    s32 (*f64)(void *, const void *);
} Type1;

extern s32 D_00167F34[];

/* Returns the result of the global net object's callback stored at offset 0x64. */
s32 func_01EA8C68(void *out, const void *address) {
    return ((Type1 *)D_00167F34[0])->f64(out, address);
}
