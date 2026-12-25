/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_dispatch.h"
#include "names/pal/levels.h"

extern s32 ssl3_num_ciphers(void);
extern s32 func_L00_004FDF10(void);

/* Returns the combined number of SSLv3 and SSLv2 cipher entries. */
s32 ssl23_cipher_count(void)
{
    s32 count = ssl3_num_ciphers();

    return count + func_L00_004FDF10();
}

/* Returns cipher `n` of the SSLv3 list followed by the SSLv2 list. */
PalMenuDispatchRecord *ssl23_cipher_at(u32 index)
{
    u32 count = ssl3_num_ciphers();

    if (index < count) {
        return func_L00_004FE770(index);
    }
    return func_L00_004FDF18__pal(index - count);
}
