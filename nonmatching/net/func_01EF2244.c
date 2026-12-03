/* Not matching yet: SIZE ours 296 / retail 280 (tools/try_func.py func_01EF2244 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
extern void func_0011A518(void *, s32, s32);
extern void func_01EF24D4(s32 *, s32);
extern s32 func_01F0682C(s32, char *, s32);
extern void func_01F0C090(char *, s32);
extern char D_0019C5D8[];

s32 func_01EF2244(s32 *arr, char *buf, s32 size)
{
    char *p = buf;
    u32 i = 0;

    func_0011A518(buf, 0, size);
    do {
        if (arr[i * 2] == 0)
            break;
        if (arr[i * 2 + 1] == 0)
            break;
        if (p != buf)
            *p++ = '&';
        p += func_01F0682C(arr[i * 2], p, size - (p - buf));
        *p++ = '=';
        p += func_01F0682C(arr[i * 2 + 1], p, size - (p - buf));
        if (size < p - buf) {
            func_01F0C090(D_0019C5D8, 0x4F);
            return 0;
        }
        i++;
    } while (i < 0x80);
    func_01EF24D4(arr, 0);
    return 1;
}
