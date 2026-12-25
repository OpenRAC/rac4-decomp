#include "common.h"
extern u8 *func_005A3780(const u8 *);
extern void *func_00476F50(void *);
extern s32 func_L01_005A4680(void *);
extern s32 func_L01_005A4648(const u8 *);
/* Stores mode and the value of func_00476F50 in the object's record, then sets or clears the
   record's active flag according to enable. */
void func_L01_005A37B8(void *object,s32 mode,s32 enable)
{
    u8 *record=func_005A3780(object);
    void *value=func_00476F50(object);
    if(record){
        *(s16 *)(record+8)=mode;
        *(void **)record=value;
        if(enable)func_L01_005A4680(object);
        else func_L01_005A4648(object);
    }
}
