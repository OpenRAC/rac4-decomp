/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct PalRuntimeContext PalRuntimeContext;
typedef struct PalRuntimeDescriptor PalRuntimeDescriptor;

extern void script_vm_init(void *, s32);
extern PalRuntimeDescriptor *script_vm_default_op_table(void);
extern u8 sslv3_client_method_table_body_l00[];

/* Initializes a script VM with its default operation table. */
void script_vm_init_default(PalRuntimeContext *context)
{
    script_vm_init(context, (s32)script_vm_default_op_table());
}

PalRuntimeDescriptor *script_vm_default_op_table(void);
