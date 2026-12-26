/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct __attribute__((packed)) { s32 f0; s32 f4; } Type1;
extern s32 *dme_runtime;
/* Copy the stored value if output exists. */
s32 dme_get_sender_address(Type1 *out)
{
    if (!out) return 23;
    *out = *(Type1 *)((char *)dme_runtime + 0x18);
    return 0;
}
