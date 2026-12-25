#include "common.h"
extern char *func_00549B18(int);
extern int func_0054A688(char *, int, int), func_00549C18(char *, int), func_0054A038(char *, int);
/* Fits an owned special mod to its weapon, removing the current one first and taking the new one
   out of the owned slots. Returns 1 on success. */
int func_0054A400(char *inventory, int mod)
{
    if (((u32)mod - 1) < 6) {
        int weapon = *(unsigned char *)(func_00549B18(mod) + 8);
        func_0054A688(inventory, weapon, 1);
        if (func_00549C18(inventory, mod) || mod == 0) {
            *(unsigned char *)(inventory + weapon * 0x44 + 0xA40) = mod;
            func_0054A038(inventory, mod);
            return 1;
        }
    }
    return 0;
}
