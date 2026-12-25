#include "common.h"
typedef struct {
    int f0, f4, f8, fC;
} Entry;
extern Entry D_00328548[];
/* Returns 0 if the table already holds this owner key and target pair, else 1. */
int func_004EA658(int owner_key, int target)
{
    int i;
    int result = 1;
    for (i = 0; i < 32; i++) {
        if (D_00328548[i].f4 == owner_key && D_00328548[i].f0 == target) {
            result = 0;
            break;
        }
    }
    return result;
}
