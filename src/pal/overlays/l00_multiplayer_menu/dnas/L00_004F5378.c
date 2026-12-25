/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern s32 D_L00_00498D74;
extern s32 D_L00_00498D88;
extern PalMenuConnection *D_L00_00498D90;
extern s32 func_L00_004F43D8(void);
extern void func_L00_004F4450(void);
extern s32 *func_L00_00566730(void);
extern s32 func_L00_004F58C0(s32 error);
extern s64 func_L00_00566910__pal(s32 handle, const void *data, u32 count, u32 flags);

/* Translate the status and release the temporary handle if one was acquired. */
s32 func_L00_004F5378(void *buffer, s32 length)
{
    s32 handle;
    s32 result;

    handle = func_L00_004F43D8();
    if (D_L00_00498D88) {
        result = SSL_write(D_L00_00498D90, buffer, length);
        if (result < 0) {
            if (*func_L00_00566730() == 0x71) {
                result = func_L00_004F58C0(*func_L00_00566730());
            } else {
                result = -0x262;
            }
        }
    } else {
        result = func_L00_00566910__pal(D_L00_00498D74, buffer, length, 0);
        if (result < 0) {
            result = func_L00_004F58C0(*func_L00_00566730());
        }
    }
    if (handle >= 0) {
        func_L00_004F4450();
    }
    return result;
}
