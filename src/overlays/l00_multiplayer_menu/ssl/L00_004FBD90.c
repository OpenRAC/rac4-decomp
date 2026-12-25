/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 pad0[5];
    s32 (*connect)();
    s32 pad18[13];
    void *(*get_method)(s32);
    s32 pad50[3];
} SslMethod;
extern s32 D_00498F1C[];
extern SslMethod D_00466AD0;
extern SslMethod *func_L00_004FD9E8(void);
extern s32 D_004FBEE8();
extern void *ssl2_client_method_for_version(s32);

/* Return the client method that speaks SSL 2, SSL 3 and TLS: the base method with its own connect
 * and method lookup functions, copied on the first call. */
SslMethod *func_L00_004FBD90(void) {
    if (D_00498F1C[0] != 0) {
        D_00498F1C[0] = 0;
        D_00466AD0 = *func_L00_004FD9E8();
        D_00466AD0.connect = D_004FBEE8;
        D_00466AD0.get_method = ssl2_client_method_for_version;
    }
    return &D_00466AD0;
}
