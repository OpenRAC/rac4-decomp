/* Not matching yet: SIZE ours 372 / retail 360 (tools/try_func.py func_001550F8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
u32 func_001550F8(s32 arg0, u32 arg1, u16 *arg2, s32 arg3) {
    u32 key = arg0 & 0xFF;
    u32 high = 0x80000000;
    s32 low = 0;
    s32 hi = arg3 - 1;
    s32 mid;
    s32 sel;

    if (hi >= 0) {
        do {
            mid = (low + hi) / 2;
            if (key < ((u8 *)(arg2 + mid * 5))[1]) {
                hi = mid - 1;
            } else if (((u8 *)(arg2 + mid * 5))[1] < key) {
                low = mid + 1;
            } else {
                if ((arg2[mid * 5] & 2) != 0) {
                    if (((arg1 >> 2) & 1) == 0)
                        return key | high;
                    high |= 0x40000000;
                }
                sel = 3;
                if ((arg1 >> 3) & 1) {
                    if ((arg1 & 1) == 0)
                        sel = 2;
                } else {
                    sel = 1;
                    if (((arg1 >> 1) & 1) == 0) {
                        if ((arg1 & 1) == 0)
                            sel = 0;
                    } else {
                        sel ^= arg2[mid * 5] & 1;
                    }
                }
                if (sel == 1)
                    return arg2[mid * 5 + 2];
                if (sel < 2)
                    return arg2[mid * 5 + 1];
                if (sel == 2)
                    return arg2[mid * 5 + 3];
                if (sel == 3)
                    return arg2[mid * 5 + 4];
                return arg2[mid * 5 + 1];
            }
            if (hi < low)
                break;
        } while (1);
    }
    return key | high;
}
