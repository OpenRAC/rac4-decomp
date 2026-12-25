/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void *crypto_malloc(s32);
extern s32 func_L00_00516F10(void);
/* Allocates the data of a certificate directory lookup, with a scratch buffer and empty list,
   and stores it in the lookup. Returns 1 on success. */
s32 new_dir(u8 *lookup) {
    u8 *dir_data = crypto_malloc(0x14);
    s32 buffer;
    if (dir_data == 0) return 0;
    buffer = func_L00_00516F10();
    *(s32 *)dir_data = buffer;
    if (buffer == 0) {
        func_004FAD28(dir_data);
        return 0;
    }
    *(s32 *)(dir_data + 4) = 0;
    *(s32 *)(dir_data + 8) = 0;
    *(s32 *)(dir_data + 0xC) = 0;
    *(s32 *)(dir_data + 0x10) = 0;
    *(s32 *)(lookup + 0xC) = (s32)dir_data;
    return 1;
}
