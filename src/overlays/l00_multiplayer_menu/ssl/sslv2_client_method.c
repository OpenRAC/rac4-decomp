/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[5];
    s32 (*connect)();
    s32 pad18[13];
    void *(*get_method)(s32);
    s32 pad50[3];
} SslMethod;
extern s32 sslv2_client_method_uninitialized[];
extern SslMethod sslv2_client_method_data;
extern SslMethod *ssl2_base_method(void);
extern s32 sslv2_client_connect();
extern void *ssl2_client_method_for_version(s32);

/* Returns the SSL 2 client method: the base method with its own connect and method lookup
   functions, copied on the first call. */
SslMethod *sslv2_client_method(void) {
    if (sslv2_client_method_uninitialized[0] != 0) {
        sslv2_client_method_uninitialized[0] = 0;
        sslv2_client_method_data = *ssl2_base_method();
        sslv2_client_method_data.connect = sslv2_client_connect;
        sslv2_client_method_data.get_method = ssl2_client_method_for_version;
    }
    return &sslv2_client_method_data;
}
