#include "common.h"
extern u8 *func_L00_005F44F8(const u8 *);
extern void *func_L00_005EDEE8(void *);
extern s32 func_L01_005A89F8(void *);
extern s32 func_L01_005A89C0(const u8 *);
/* PAL callers supply a flag and an optional pointer that this implementation ignores. */
void func_L01_005A7B30(void *object, s32 mode, s32 enable, s32 unusedFlag, void *unusedData)
{
    u8 *record=func_L00_005F44F8(object);
    void *value=func_L00_005EDEE8(object);
    if(record){
        *(s16 *)(record+8)=mode;
        *(void **)record=value;
        if(enable)func_L01_005A89F8(object);
        else func_L01_005A89C0(object);
    }
}
