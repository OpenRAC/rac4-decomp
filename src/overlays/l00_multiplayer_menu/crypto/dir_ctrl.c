/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_00541FA8();
extern s32 func_00541FC8();
extern s32 func_11EDA0(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 add_cert_dir(s32, s32, s32);

/* Certificate directory lookup control: for request 2 adds the given directory list, or for type
   3 the default one from the environment, reporting an error if it cannot be added. */
s32 dir_ctrl(void *lookup, s32 command, s32 path, s64 type) {
    s32 dir_data = *(s32 *)((u8 *)lookup + 0xC);
    s32 result = 0;
    if (command == 2) {
        if (type == 3) {
            result = add_cert_dir(dir_data, func_00541FA8(), 1);
            if (result == 0) {
                ERR_put_error(0xB, 0xD7, 0x9C, 0, 0);
            } else {
                result = add_cert_dir(dir_data, func_11EDA0(func_00541FC8()), 1);
            }
        } else {
            result = add_cert_dir(dir_data, path, type);
        }
    }
    return result;
}
