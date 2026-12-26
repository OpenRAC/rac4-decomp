#include "common.h"
#include "names/levels.h"

typedef struct Type2 {
    char pad0[0x20];
    unsigned char f20;
    char pad21[0x7];
    int f28;
} Type2;

typedef struct Type3 {
    char pad0[0x1FC];
    Type2 *f1FC;
} Type3;

typedef struct Type1 {
    char pad0[0xAC];
    Type3 *fAC;
} Type1;

int func_00596F28(Type2 *);
int moby_shares_line_to_target(Type1 *, Type2 *);
extern Type2 *D_0028D220[];
extern Type2 *D_00222D38;

/* Keeps the current target while it stays valid, otherwise takes the first listed candidate that
   qualifies and is seen in about the same direction. */
void func_L01_00501418(Type1 *moby) {
    Type3 *vars = moby->fAC;
    Type2 *candidate;
    Type2 **entry;

    Type2 *target = vars->f1FC;
    if (target != 0) {
        if (target->f20 == 0xFE) goto clear;
        if (target->f20 == 0xFD) goto clear;
        if (!moby_shares_line_to_target(moby, target)) {
        clear:
            vars->f1FC = 0;
        }
        if (vars->f1FC != 0) {
            return;
        }
    }
    entry = D_0028D220;
    candidate = *entry;
    if (candidate != 0) {
        do {
            if ((candidate->f28 != 0 || candidate == D_00222D38) && func_00596F28(candidate)) {
                if (moby_shares_line_to_target(moby, candidate)) {
                    vars->f1FC = candidate;
                    break;
                }
            }
            entry++;
            candidate = *entry;
        } while (candidate != 0);
    }
}
