/* Not matching yet: SIZE ours 220 / retail 224 (tools/try_func.py func_01F0435C --diff). Not part of the build. */
extern s32 D_0019E050[];
extern s32 func_01F0414C(s32 *arg0, s32 arg1);
extern void func_01F041A0(char *arg0, s32 arg1, s32 arg2);
extern void func_01F0C090(char *arg0, s32 arg1);

void func_01F0435C(char *arg0, s32 arg1, s32 arg2)
{
    char *base = arg0;
    s32 i;

    if (arg1 == 0 || arg2 == 0)
        func_01F0C090((char *)D_0019E050, 0x5A);

    for (i = 0; i < *(s32 *)(base + 0x200); i++) {
        if (func_01F0414C((s32 *)arg0, arg1) != 0)
            return;
        arg0 += 8;
    }

    if (*(s32 *)(base + 0x200) < 0x40) {
        func_01F041A0(base + *(s32 *)(base + 0x200) * 8, arg1, arg2);
        *(s32 *)(base + 0x200) += 1;
    } else {
        func_01F0C090((char *)D_0019E050, 0x75);
    }
}
