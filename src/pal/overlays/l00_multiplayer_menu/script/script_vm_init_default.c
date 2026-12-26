/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct PalRuntimeContext PalRuntimeContext;
typedef struct PalRuntimeDescriptor PalRuntimeDescriptor;

extern void script_vm_init(void *, s32);
extern PalRuntimeDescriptor *script_vm_default_op_table(void);
extern u8 D_L00_004A3A70[];

/* Initializes a script VM with its default operation table. */
void script_vm_init_default(PalRuntimeContext *context)
{
    script_vm_init(context, (s32)script_vm_default_op_table());
}

PalRuntimeDescriptor *script_vm_default_op_table(void)
{
    return (PalRuntimeDescriptor *)D_L00_004A3A70;
}
