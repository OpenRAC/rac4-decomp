/* Not matching yet: BYTES 18/168 (tools/try_func.py func_0011C798 --diff). Not part of the build. */
/* Parses an open-mode string (r/w/a, optional '+') into flags in *arg2; returns the mode bits, or 0 with *arg0 = 0x16. */
s32 func_0011C798(s32 *arg0, char *arg1, s32 *arg2)
{
    s32 ret;
    s32 m;
    s32 o;

    switch (arg1[0]) {
    case 'r':
        ret = 4;
        m = 0;
        o = 0;
        break;
    case 'w':
        ret = 8;
        m = 1;
        o = 0x600;
        break;
    case 'a':
        ret = 0x108;
        m = 1;
        o = 0x208;
        break;
    default:
        *arg0 = 0x16;
        return 0;
    }
    if (arg1[1] == '+' || arg1[2] == '+') {
        ret = 0x10;
        m = 2;
    }
    *arg2 = m | o;
    return ret;
}
