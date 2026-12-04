/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct PalRuntimeContext PalRuntimeContext;
typedef struct PalRuntimeDescriptor PalRuntimeDescriptor;

extern void func_L00_005522A8(void *, s32);
extern PalRuntimeDescriptor *func_L00_00552930(void);
extern u8 D_L00_004A3A70[];

void func_L00_00552508(PalRuntimeContext *context)
{
    func_L00_005522A8(context, (s32)func_L00_00552930());
}

PalRuntimeDescriptor *func_L00_00552930(void)
{
    return (PalRuntimeDescriptor *)D_L00_004A3A70;
}
