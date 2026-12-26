/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* The text that the function returns, and the names of the values that have no digits. */
extern char libc_float_text_buffer[] __attribute__((aligned(8)));
extern char str_inf[] __attribute__((aligned(8)));
extern char libc_float_infinity_text[] __attribute__((aligned(8)));
extern char libc_float_nan_text[] __attribute__((aligned(8)));

extern s32 round_decimal_digits(char *, s32);
extern char *int_to_string(s32, char *, u32);
extern f64 libc_floor(f64);
extern f64 libc_fmod(f64, f64);

typedef union {
    f64 value;
    struct {
        s32 low;
        s32 high;
    } word;
} DoubleWords;

/* Formats a double for the printf conversions e, f and g into a shared buffer and returns it. A
   minus sign goes to *sign when sign is given. precision_arg digits follow the point, and
   strip_zeros removes the zeros at the end. The do { } while (0) blocks do nothing by themselves:
   the compiler counts what stands in them as used more often when it gives out registers, and it
   does not move an instruction over their ends. Without them other registers come out. */
char *libc_format_float(f64 value, s32 precision_arg, char format, s32 strip_zeros, char *sign) {
    DoubleWords bits;
    char *digits;
    char digit_char;
    f64 integer_part;
    f64 tolerance;
    s32 exponent;
    s32 n;
    s32 right;
    s32 digit;
    s32 length;
    s32 precision;
    s32 i;
    u32 high;
    s32 low;
    u32 top;
    u32 negative;
    u32 mantissa;

    do {
        do {
            do {
                bits.value = value;
                high = bits.word.high;
                low = bits.word.low;
            } while (0);
            mantissa = high & 0xFFFFF;
            top = high >> 20;
            negative = top & 0x800;
            top &= 0x7FF;
        } while (0);
    } while (0);
    if (top == 0x7FF) {
        if (mantissa == 0 && low == 0) {
            if (negative) {
                __builtin_memcpy(libc_float_text_buffer, str_inf, 5);
            } else {
                __builtin_memcpy(libc_float_text_buffer, libc_float_infinity_text, 4);
            }
        } else {
            __builtin_memcpy(libc_float_text_buffer, libc_float_nan_text, 4);
        }
        return libc_float_text_buffer;
    }

    precision = precision_arg;
    n = 0;
    if (value < 0) {
        if (sign) {
            sign[0] = '-';
            digits = libc_float_text_buffer;
        } else {
            libc_float_text_buffer[0] = '-';
            digits = libc_float_text_buffer + 1;
        }
        value = 0 - value;
    } else {
        digits = libc_float_text_buffer;
    }

    if (value >= 1.0) {
        integer_part = libc_floor(value);
        value = value - integer_part;
        /* The digits before the point, last one first. */
        do {
            do {
            next_digit:
                if (n >= 163) {
                    goto reverse;
                }
                digit = (s32)libc_fmod(integer_part, 10.0);
            } while (0);
            digit_char = digit + '0';
            digits[n] = digit_char;
        } while (0);
        integer_part = (integer_part - (f64)digit) * 0.1;
        n++;
        if (!(integer_part < 1.0)) {
            goto next_digit;
        }
    reverse:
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
                while ((value *= 10.0) < 1.0 && exponent >= -1020) {
                    exponent--;
                }
                exponent--;
            }
            if (value >= 1.0) {
                value = value * 0.1;
                precision = precision_arg + 1;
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
        digit = (s32)value;
        value -= (f64)digit;
        tolerance *= 10.0;
        if (n >= length || value < tolerance || value > 1.0 - tolerance) {
            goto round;
        }
        digits[n++] = digit + '0';
    }
round:
    if (value >= 0.5) {
        digit = digit + 1;
    }
    digits[n] = digit + '0';
    n++;
    while (n <= length) {
        digits[n] = '0';
        n++;
    }
    if (round_decimal_digits(digits, length + 1) == 0) {
        digits[0] = '1';
        exponent = exponent + 1;
        length = length + 1;
    }
    if (precision_arg != 0) {
        i = 1;
        if (format == 'f' && exponent > 0) {
            i = exponent;
        }
        for (n = length; i < n; n--) {
            digits[n] = digits[n - 1];
        }
        digits[i] = '.';
    } else {
        length = length - 1;
    }
    if (strip_zeros != 0) {
        while (length != 0 && digits[length] == '0') {
            length--;
        }
        if (digits[length] == '.') {
            length--;
        }
    }
    if (format != 'f') {
        digits[++length] = format;
        if (exponent >= 0) {
            if (exponent != 0) {
                exponent--;
            }
            digits[++length] = '+';
            if (exponent < 10) {
                digits[++length] = '0';
            }
        } else {
            digits[++length] = '-';
            if (exponent > -10) {
                digits[++length] = '0';
            }
            exponent = -exponent;
        }
        int_to_string(exponent, digits + ++length, 10);
    } else {
        digits[length + 1] = 0;
    }
    return libc_float_text_buffer;
}
