#include "common.h"
#include "names/levels.h"

s32 objective_check_hit_goal(void *);
s32 objective_check_restrictions(void *);
s32 objective_check_count_goal(void *);
s32 func_L01_004985A0(void *);
s32 objective_all_missions_cleared(void *);
// Run each enabled check of the owner at +0xAC; 1 only if all pass and state +0x20 is 1.
s32 objective_check_all_conditions(unsigned char *arg0) {
    unsigned char *owner;
    if (arg0[0x20] != 1) {
        return 0;
    }
    owner = *(unsigned char **)(arg0 + 0xAC);
    if (*(s32 *)(owner + 0x10) != 0 && objective_check_hit_goal(arg0) == 0) {
        return 0;
    }
    if (*(s32 *)(owner + 0x30) != 0 && objective_check_restrictions(arg0) == 0) {
        return 0;
    }
    if (*(s32 *)(owner + 0x50) != 0 && objective_check_count_goal(arg0) == 0) {
        return 0;
    }
    if (*(s32 *)(owner + 0x60) != 0 && func_L01_004985A0(arg0) == 0) {
        return 0;
    }
    if (*(s32 *)(owner + 0x70) != 0 && objective_all_missions_cleared(arg0) == 0) {
        return 0;
    }
    return 1;
}
