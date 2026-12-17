/* cflags: @ee296 -O2 -G0 */
#include "pal/client_request.h"
extern s32 D_0016F8E4[];
extern Request *D_0016F8DC;

extern void *func_0011A370(void *, const void *, s32);
extern s32 D_0016F8D4[];
extern char D_001A3EA8[];
extern char D_001A3ED0[];
extern char D_001A3F00[];

/* Sends request 8 through the shared buffer at D_0016F8DC and copies the reply into arg2. */
s32 func_00151EE8(s32 arg0, s32 arg1, u8 *arg2, s32 *arg3)
{
    Request *p;
    s32 result;

    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    if (arg2 == NULL) {
        func_0011D5D8(D_001A3EA8);
        return 0x80000004;
    }
    if ((arg3 == NULL) || (D_0016F8D4[0] < *arg3)) {
        func_0011D5D8(D_001A3ED0);
        return 0x80000004;
    }
    func_00126BE0(D_0016F8E4[0]);
    p = D_0016F8DC;
    p->value = arg0;
    p->size = *arg3;
    p->option = arg1;
    if (func_0012A718(D_1B9300, 8, 0, D_0016F8DC, 0x30,
                      D_0016F8DC, ((*arg3 + 0x3F) >> 4) << 4, 0, 0) == 0) {
        result = D_0016F8DC->result;
        func_0011A370(arg2, (u8 *)(D_0016F8DC + 1), D_0016F8DC->size);
        *arg3 = D_0016F8DC->size;
        func_00126BC0(D_0016F8E4[0]);
        return result;
    }
    *arg3 = 0;
    func_0011D5D8(D_001A3F00);
    func_00126BC0(D_0016F8E4[0]);
    return 0x80000000;
}
