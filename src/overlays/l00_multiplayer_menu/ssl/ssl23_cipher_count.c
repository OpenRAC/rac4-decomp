/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
typedef struct {
    s32 f0;
    u8 pad04[4];
    s64 f08;
    u8 pad10[0x18];
} PalMenuDispatchRecord;

PalMenuDispatchRecord *ssl2_grow_read_buffer(u32 index);
PalMenuDispatchRecord *func_L00_004FE770(u32 index);

extern s32 ssl3_num_ciphers(void);
extern s32 ssl2_cipher_count(void);

/* Returns the combined number of SSLv3 and SSLv2 cipher entries. */
s32 ssl23_cipher_count(void)
{
    s32 count = ssl3_num_ciphers();

    return count + ssl2_cipher_count();
}

PalMenuDispatchRecord *func_L00_004FBE70(u32 index);
