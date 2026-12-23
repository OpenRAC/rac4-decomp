/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

extern void *func_L00_004FBD90(void);
extern void *func_L00_00502050(void);
extern void *func_L00_005083B8(void);

/* Select the client method for SSLv2, SSLv3 or TLS 1.0 by version.
 * Return null if unsupported. */
void *func_L00_004FAD58(s32 version) {
    if (version == 2) {
        return func_L00_004FBD90();
    } else if (version == 0x300) {
        return func_L00_00502050();
    } else if (version == 0x301) {
        return func_L00_005083B8();
    } else {
        return 0;
    }
}
