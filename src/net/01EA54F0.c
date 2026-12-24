/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char pad0[0x20]; s32 f20; } Entry;
typedef struct { Entry *f0[0x11D]; void *f474; } Session;
typedef struct { char pad0[0x18]; s32 f18[2]; s32 f20; } Clock;
typedef struct {
    char pad0[8];
    s32 (*f8)(void *, s32, s32 *);
    s32 (*fC)(void *, s32, s32, s32 *, s32 *);
} Api;

extern Clock *D_00167EFC;
extern Api *D_00167F3C;
extern s32 func_01EA55E8(void);
extern void func_01EA1368(s32, Session *, s32, s32, s32);

/* Looks a member up through the network interface and, when it is known, passes the call on. */
void func_01EA54F0(u16 index, s32 arg1, s32 arg2, s32 check, Session *session) {
    s32 id = -1;

    if (D_00167F3C->f8(session->f474, index, &id) != 0) {
        return;
    }
    if (D_00167F3C->fC(session->f474, index, id, D_00167EFC->f18, &D_00167EFC->f20) != 0) {
        return;
    }
    if (check != 0) {
        if (session->f0[index] == NULL || session->f0[index]->f20 == 0) {
            return;
        }
    }
    func_01EA1368(func_01EA55E8(), session, index, arg1, arg2);
}
