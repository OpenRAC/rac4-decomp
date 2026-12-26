/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 sslv3_client_method_needs_init[];
extern PalMenuConnectionMethods sslv3_client_method_data;
extern PalMenuConnectionMethods *func_L00_004FE758(void);
extern s32 ssl3_connect(void *object);
extern void *ssl3_client_method_for_version(s32 type);

/* Returns the SSL 3 client method table. On the first call it copies the SSL 3 base table and
   sets its connect and version-lookup entries. */
PalMenuConnectionMethods *sslv3_client_method(void)
{
    if (sslv3_client_method_needs_init[0] != 0) {
        sslv3_client_method_needs_init[0] = 0;
        sslv3_client_method_data = *func_L00_004FE758();
        sslv3_client_method_data.f14 = ssl3_connect;
        sslv3_client_method_data.f4C = ssl3_client_method_for_version;
    }
    return &sslv3_client_method_data;
}

/* Returns the SSL 3 client method table for protocol version 0x300, and NULL for any other
   version. */
void *ssl3_client_method_for_version(s32 version)
{
    if (version == 0x300) {
        return sslv3_client_method();
    }
    return NULL;
}
