/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 ber_parse_tree(s32);                         /* extern */

/* Parses input data into the script VM node table and, if nodes were added, makes the first new
   one current. Returns the parse status. */
s32 script_vm_parse_input(void *vm) {
    s32 first_node;
    s32 status;

    first_node = (*(s32 *)((u8 *)(vm) + 8));
    status = ber_parse_tree(vm + 8);
    if (status == 0) {
        if (first_node != (*(s32 *)((u8 *)(vm) + 8))) {
            (*(s32 *)((u8 *)(vm) + 0xD0)) = first_node;
        }
    }
    return status;
}
