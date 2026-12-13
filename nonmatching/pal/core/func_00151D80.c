/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 38/356 (12 words differ).
 * First differing words at +0xC4, +0xC8, +0xCC, +0xD0.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_00151D80 nonmatching/pal/core/func_00151D80.c --diff
 */
#include "common.h"
typedef struct {
    u8 bytes[12];
    u16 tail;
} Name;
typedef struct {
    int result, pad, id, value, reserved[4];
    Name name;
} Request;
extern int D_0016F964;
extern Request *D_0016F95C;
extern char D_001A3E60[], D_001A3E88[], D_001A3EB8[], D_001A3EE8[], D_001B9380[];
extern s32 func_0011D5D8(const char *, ...);
extern int func_00126BE0(int);
extern int func_00126BC0(int);
extern int func_0012A718(void *, int, int, void *, int, void *, int, void *, void *);
int func_00151D80(int id, const Name *name, int *out) {
    int result;
    if (D_0016F964 == -1)
        return 0x8000000a;
    if (!out) {
        func_0011D5D8(D_001A3E60);
        return 0x80000004;
    }
    if (!name) {
        func_0011D5D8(D_001A3E88);
        return 0x80000004;
    }
    if (!name->bytes[0]) {
        func_0011D5D8(D_001A3EB8);
        return 0x80000004;
    }
    func_00126BE0(D_0016F964);
    D_0016F95C->id = id;
    __builtin_memcpy(&D_0016F95C->name, name, sizeof(Name));
    if (!func_0012A718(D_001B9380, 2, 0, D_0016F95C, 48, D_0016F95C, 32, NULL, NULL)) {
        result = D_0016F95C->result;
        *out = D_0016F95C->value;
        func_00126BC0(D_0016F964);
        return result;
    }
    func_0011D5D8(D_001A3EE8);
    func_00126BC0(D_0016F964);
    return 0x80000000;
}
