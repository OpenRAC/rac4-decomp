/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 32/276 (25 words differ).
 * First differing words at +0x4, +0x8, +0x10, +0x18.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_0015B858 nonmatching/pal/core/func_0015B858.c --diff
 */
#include "common.h"
typedef struct {
    int id, flag;
    char name[320];
    int args[13], end;
} Record;
extern struct {
    char pad[0x490];
    Record rec;
} D_001721E0;
extern struct {
    u8 *ptr;
    int pad[4];
} D_0021E070;
extern void func_0011A518(void *, int, int);
extern int func_00161138(void);
extern int func_00161168(void);
extern void func_0011A9EC(char *, char *);
void func_0015B858(char *name, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, int l, int m) {
    func_0011A518(&D_001721E0.rec, 0, 0x180);
    D_001721E0.rec.id = func_00161138();
    D_001721E0.rec.flag = D_0021E070.ptr[0x1a6];
    func_0011A9EC(D_001721E0.rec.name, name);
    D_001721E0.rec.args[0] = a;
    D_001721E0.rec.args[1] = b;
    D_001721E0.rec.args[2] = c;
    D_001721E0.rec.args[3] = d;
    D_001721E0.rec.args[4] = e;
    D_001721E0.rec.args[5] = f;
    D_001721E0.rec.args[6] = g;
    D_001721E0.rec.args[7] = h;
    D_001721E0.rec.args[8] = i;
    D_001721E0.rec.args[9] = j;
    D_001721E0.rec.args[10] = k;
    D_001721E0.rec.args[11] = l;
    D_001721E0.rec.args[12] = m;
    D_001721E0.rec.end = func_00161168();
}
