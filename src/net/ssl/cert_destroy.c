/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0xC]; void (*fC)(void); } Obj;
extern Obj *D_0016AC20;
/* Releases a certificate through its own release routine and forgets the built-in one if it is
   that. */
void cert_destroy(Obj *certificate) {
    if (certificate != 0 && certificate->fC != 0) {
        certificate->fC();
        if (certificate == D_0016AC20) {
            D_0016AC20 = 0;
        }
    }
}
