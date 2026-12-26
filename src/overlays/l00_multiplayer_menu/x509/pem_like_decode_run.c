/* cflags: @ee29 -O2 -G0 */
#include "menu_lookup.h"
#include "names/levels.h"

extern void script_vm_init_default(void *);
extern s32 script_vm_set_host_callback(u8 *a0, s32 a1);
extern s32 script_vm_load_program(void *, MenuLookupSpec *);
extern void script_vm_free(void *);
extern void script_vm_reset(void *arg0);
extern s32 script_vm_parse_input();
extern s32 script_vm_run(void *, s32);
extern void script_query_node(void);

/* Runs the decoder in the given script VM, or a temporary one on the stack: loads the
   specification, parses the input and runs the program. Returns 0 or the failing step status. */
s32 pem_like_decode_run(void *vm, MenuLookupSpec *spec, s32 host_arg, s32 data, s32 data_length, s32 used) {
    u8 local_vm[0xF0];
    void *p;
    s32 status;

    if (vm == 0) {
        script_vm_init_default(local_vm);
        script_vm_set_host_callback(local_vm, (s32)script_query_node);
        p = local_vm;
    } else {
        script_vm_reset(vm);
        p = vm;
    }
    if (spec == 0 || (status = script_vm_load_program(p, spec)) == 0) {
        status = script_vm_parse_input(p, data, data_length, used);
        if (status == 0) {
            status = script_vm_run(p, host_arg);
        }
    }
    if (vm == 0) {
        script_vm_free(local_vm);
    }
    return status;
}
