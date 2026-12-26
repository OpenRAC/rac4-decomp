/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 (*ssl_name_decode_reader[])(void *, u8 **, long);

/* Return the decoded X.509 name or null if the DER reader is missing. */
s32 ssl_dispatch_name_decode(void *name, u8 **data, long length) {
    if (ssl_name_decode_reader[0] != 0) {
        return ssl_name_decode_reader[0](name, data, length);
    }
    ERR_put_error(26, 125, 14, 0, 0);
    return 0;
}
