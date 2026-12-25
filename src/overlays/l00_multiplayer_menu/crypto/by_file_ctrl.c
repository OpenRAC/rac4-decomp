/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 func_00541FB8(void);
s32 func_00541FD8(void);
s32 func_11EDA0(s32);
void ERR_put_error(s32, s32, s32, s32, s32);
s32 x509_load_cert_file(s32, s32, s32);

/* Certificate file lookup control: for request 1 loads the given file, or for type 3 the default
   one from the environment. Returns 1 if anything was loaded. */
s32 by_file_ctrl(s32 lookup, s32 command, s32 path, s64 type) {
    s32 result = 0;
    if (command == 1) {
        if (type == 3) {
            result = x509_load_cert_file(lookup, func_00541FB8(), 1);
            if (result == 0) {
                ERR_put_error(0xB, 0xD6, 0x9D, 0, 0);
            } else {
                result = x509_load_cert_file(lookup, func_11EDA0(func_00541FD8()), 1);
            }
        } else {
            result = x509_load_cert_file(lookup, path, type);
        }
    }
    return result != 0;
}
