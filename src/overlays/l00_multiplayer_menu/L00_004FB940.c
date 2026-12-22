/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
typedef struct {
    s32 f0;
    u8 pad04[4];
    s64 f08;
    u8 pad10[0x18];
} PalMenuDispatchRecord;

PalMenuDispatchRecord *func_L00_004FDF18(u32 index);
PalMenuDispatchRecord *func_L00_004FE770(u32 index);

extern s32 func_L00_004FE268(void);
extern s32 func_L00_004FDA10(void);

s32 func_L00_004FB940(void)
{
    s32 count = func_L00_004FE268();

    return count + func_L00_004FDA10();
}

PalMenuDispatchRecord *func_L00_004FBE70(u32 index);
