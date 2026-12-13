/* PAL SCES_532.85 near miss. BYTES 0/328 after relocation masking. Link unverified.
 * Check the switch table in .rodata at link time before promotion.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00710E58 nonmatching/pal/l00_multiplayer_menu/func_L00_00710E58.c --diff
 */
#include "common.h"
typedef struct MenuOptionMixedValues MenuOptionMixedValues;
typedef struct {
    u8 enabled;
    int op, value;
} Rule;
typedef struct {
    u8 pad[0x118];
    Rule rules[70];
} Filter;
typedef struct {
    u8 pad[12];
    u8 skip;
    u8 rest[3];
} Option;
extern Option D_L00_004B7310[];
extern void func_L00_007102F0(int, int *, int);
extern int func_L00_007102B0(int, int);
extern int func_L00_00710440(int, const MenuOptionMixedValues *);
int func_L00_00710E58(Filter *filter, const MenuOptionMixedValues *values) {
    int i, ok = 1;
    int word, limit, current;
    for (i = 0; i < 70 && ok; i++) {
        Rule *r = &filter->rules[i];
        Option *o = &D_L00_004B7310[i];
        if (r->enabled && !o->skip) {
            func_L00_007102F0(i, &word, r->value);
            limit = func_L00_007102B0(i, word);
            current = func_L00_00710440(i, values);
            switch (r->op) {
            case 0:
                ok = current < limit;
                break;
            case 1:
                ok = current <= limit;
                break;
            case 2:
                ok = current == limit;
                break;
            case 3:
                ok = current >= limit;
                break;
            case 4:
                ok = current > limit;
                break;
            case 5:
                ok = current != limit;
                break;
            }
        }
    }
    return ok;
}
