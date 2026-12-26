/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 *net_errno_ptr_forward(void);
extern s32 dnas_socket_error(s32);

// Turns a status into an error code: -1 converts the last error (-0x271 becomes -0x267),
// 1 to 4 give -0x263 to -0x266, and anything else gives -0x267.
s32 dnas_resolver_error(s32 arg0)
{
    s32 r;

    switch (arg0) {
    case -1:
        r = dnas_socket_error(*net_errno_ptr_forward());
        if (r == -0x271) {
            r = -0x267;
        }
        break;
    case 1:
        r = -0x263;
        break;
    case 2:
        r = -0x264;
        break;
    case 3:
        r = -0x265;
        break;
    case 4:
        r = -0x266;
        break;
    default:
        r = -0x267;
        break;
    }
    return r;
}
