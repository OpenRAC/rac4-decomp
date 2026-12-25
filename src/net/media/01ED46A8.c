/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { s32 f0; s32 f4; s8 f8; s8 f9; char _pA[6]; u32 f10; s16 f14; char f16[1]; } Msg;
typedef void (*Cb)(s32, u32 *, s32);
extern char D_00169C48[];
extern char D_00197EF8[];
extern char D_00169BC8[];
extern s32 D_00169BBC;
extern Cb D_00169C90;
extern s32 libc_sprintf(char *, const char *, ...);
extern char *libc_strncpy(char *, const char *, s32);
/* Response handler for the connect request: logs it, copies the returned string, marks the state
   when the status is 2 or 3, and calls the stored callback. */
void func_01ED46A8(s32 a, s32 b, s32 c, Msg *message) {
    u32 x;
    s32 status;
    s32 request_id = message->f0;
    libc_sprintf(D_00169C48, D_00197EF8, message->f8, message->f9);
    libc_strncpy(D_00169BC8, message->f16, message->f14);
    status = message->f4;
    if (status == 0) {
        x = message->f10;
        if (x < 4) {
            if (x >= 2) {
                D_00169BBC = 2;
            }
        }
    } else {
        x = 0;
    }
    if (D_00169C90 != 0) {
        D_00169C90(status, &x, request_id);
    }
}
