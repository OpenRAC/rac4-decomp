/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern s32 D_00499704[];
extern PalMenuConnectionMethods D_00466BE0;
extern PalMenuConnectionMethods *func_L00_004FE758(void);
extern s32 ssl3_connect(void *object);
extern void *ssl3_client_method_for_version(s32 type);

/* Returns the SSL 3 client method table. On the first call it copies the SSL 3 base table and
   sets its connect and version-lookup entries. */
PalMenuConnectionMethods *func_L00_00502550(void)
{
    if (D_00499704[0] != 0) {
        D_00499704[0] = 0;
        D_00466BE0 = *func_L00_004FE758();
        D_00466BE0.f14 = ssl3_connect;
        D_00466BE0.f4C = ssl3_client_method_for_version;
    }
    return &D_00466BE0;
}

/* Returns the SSL 3 client method table for protocol version 0x300, and NULL for any other
   version. */
void *ssl3_client_method_for_version(s32 version)
{
    if (version == 0x300) {
        return func_L00_00502550();
    }
    return NULL;
}
