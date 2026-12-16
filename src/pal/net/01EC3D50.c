/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "net_configured_address.h"

extern s32 func_01EC3460(void);
extern s32 func_01EC3498(void);

/* Read the configured word while the local context is held. */
s32 func_01EC3D50(s32 *out)
{
    s32 status = func_01EC3460();
    s32 result;

    if (status != 0) {
        return status;
    }
    result = func_01EA7D48(out);
    func_01EC3498();
    return result;
}
