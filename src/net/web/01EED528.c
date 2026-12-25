/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_state.h"
#include "names/resident_data.h"

typedef struct X X;
typedef struct { char _p0[0xC]; void (*fC)(X *, s32); } Vt;
struct X { char _p0[0x10]; Vt *f10; };
s32 func_01EEE12C(void);
X *func_01EEE45C();
/* Records the first network error and reports it to the host interface; does nothing if one is
   already set or the code is 0. */
void func_01EED528(s32 error) {
    X *host;
    if (web_error_code != 0) {
        return;
    }
    if (error == 0) {
        return;
    }
    web_error_code = error;
    if (func_01EEE12C() == 0) {
        return;
    }
    host = func_01EEE45C();
    if (host == 0) {
        return;
    }
    host->f10->fC(host, error);
}
