#include "common.h"

extern const char *D_004EE640[];
extern const char D_004C0C98[];
extern void func_L00_00764B20(void);

const char *func_L00_00764B80(s32 index)
{
    const char *result;

    if (D_004EE640[0] == NULL)
        func_L00_00764B20();

    switch (index) {
    case 0:
        result = D_004EE640[0];
        break;
    case 3:
        result = D_004EE640[1];
        break;
    case 4:
        result = D_004EE640[2];
        break;
    case 1:
        result = D_004EE640[3];
        break;
    case 2:
        result = D_004EE640[4];
        break;
    default:
        result = D_004C0C98;
        break;
    }
    return result;
}
