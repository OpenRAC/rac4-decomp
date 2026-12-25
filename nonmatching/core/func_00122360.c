/* Not matching yet: BYTES 36/1468 (17 words differ) (tools/try_func.py func_00122360 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
#include "common.h"


extern char D_001A5188[];
extern u8 D_00192860[];
extern u8 D_00192868[];
extern u8 D_00192870[];
extern s32 func_001221D8(char *, s32);
extern char *func_001222C0(s32, char *, u32);
extern double func_0011B190(double);
extern double func_0011B380(double, double);
extern double func_00130E90(double, u64);

/* Formats a double for the printf conversions e, f and g into a shared buffer and returns it. A
   minus sign goes to *sign when sign is given. */
char *func_00122360(double value, s32 precision_arg, char format, s32 strip_zeros, char *sign) {
    union {
        double d;
        struct {
            s32 lo;
            s32 hi;
        } parts;
    } bits;
    char *digits;
    char digit_char;
    double integer_part;
    double tolerance;
    s32 exponent;
    s32 n;
    s32 right;
    s32 digit;
    s32 length;
    s32 precision;
    s32 i;
    u32 hi;
    s32 lo;
    u32 top;
    u32 neg;
    u32 mant;

    do {
        do {
        bits.d = value;
        hi = bits.parts.hi;
        lo = bits.parts.lo;
        } while (0);
        mant = hi & 0xFFFFF;
        top = hi >> 20;
        neg = top & 0x800;
        top &= 0x7FF;
        if (top == 0x7FF) {
            if (mant == 0 && lo == 0) {
                if (neg) {
                    *(s32 *)D_001A5188 = *(s32 *)D_00192860;
                    D_001A5188[4] = D_00192860[4];
                } else {
                    *(s32 *)D_001A5188 = *(s32 *)D_00192868;
                }
            } else {
                *(s32 *)D_001A5188 = *(s32 *)D_00192870;
            }
        return D_001A5188;
        }
    } while (0);
    {
    precision = precision_arg;
    n = 0;
    if (value < 0) {
        if (sign) {
            sign[0] = '-';
            digits = D_001A5188;
        } else {
            D_001A5188[0] = '-';
            digits = D_001A5188 + 1;
        }
        value = 0 - value;
    } else {
        digits = D_001A5188;
    }

    if (value >= 1.0) {
        integer_part = func_0011B190(value);
        value = value - integer_part;
        while (n < 163) {
            digit = (int)func_0011B380(integer_part, 10.0);
            do {
                digit_char = digit + '0';
                digits[n] = digit_char;
            } while (0);
            integer_part = func_00130E90(integer_part - (double)digit, 0x3FB999999999999AULL);
            n++;
            if (integer_part < 1.0)
                break;
        }
        for (digit = 0, right = n - 1; digit < right; digit++, right--) {
            digit_char = digits[digit];
            digits[digit] = digits[right];
            digits[right] = digit_char;
        }
    }
    exponent = n;

    if (exponent == 0) {
        if (format != 'f') {
            if (value != 0) {
                while ((value *= 10.0) < 1.0 && exponent >= -1020)
                    exponent--;
                exponent--;
            }
            if (value >= 1.0) {
                do {
                    precision = precision_arg + 1;
                } while (0);
                value = func_00130E90(value, 0x3FB999999999999AULL);
            }
        } else {
            digits[0] = '0';
            n = 1;
        }
    }

    if (exponent < 0) {
        length = precision;
    } else if (format != 'f') {
        length = precision + 1;
    } else {
        length = precision + (exponent > 0 ? exponent : 1);
    }

    tolerance = 5.5511151231257827e-17;
    for (;;) {
        value *= 10.0;
        digit = (int)value;
        value -= (double)digit;
        tolerance *= 10.0;
        if (n >= length || value < tolerance || value > 1.0 - tolerance)
            goto round;
        digits[n++] = digit + '0';
    }
round:
    if (value >= 0.5)
        digit = digit + 1;
    digits[n] = digit + '0';
    n++;
    while (n <= length) {
        digits[n] = '0';
        n++;
    }
    if (func_001221D8(digits, length + 1) == 0) {
        do {
            digits[0] = '1';
            exponent = exponent + 1;
            length = length + 1;
        } while (0);
    }
    if (precision_arg != 0) {
        i = 1;
        if (format == 'f' && exponent > 0)
            i = exponent;
        for (n = length; i < n; n--)
            digits[n] = digits[n - 1];
        digits[i] = '.';
    } else {
        length = length - 1;
    }
    if (strip_zeros == 0)
        goto skip;
    while (length != 0 && digits[length] == '0') length--;
    if (digits[length] == '.') length--;
skip:
    if (format != 'f') {
        digits[++length] = format;
        if (exponent >= 0) {
            if (exponent != 0) exponent--;
            digits[++length] = '+';
            if (exponent < 10) digits[++length] = '0';
        } else {
            digits[++length] = '-';
            if (exponent > -10) digits[++length] = '0';
            exponent = -exponent;
        }
        func_001222C0(exponent, digits + ++length, 10);
    } else {
        digits[length + 1] = 0;
    }
    }
    return D_001A5188;
}
