/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/loader.h"

typedef s32 (*Write)(void *context, s32 *remaining, s32 character);

extern void loader_putc(s32);
extern s32 loader_kprintf_core(Write write, void *context, u32 count, const char *format, void *arguments);
extern s32 loader_disable_interrupts(void);
extern s32 loader_enable_interrupts(void);

/* Sends a character of loader_kprintf's output to the serial port. */
s32 loader_kprintf_serial_putc(void *context, s32 *remaining, s32 character) {
    if (character != 0) {
        loader_putc(character);
    }
    return 1;
}

/* Prints through write into the space that is left, and takes what it wrote off that space. */
s32 loader_kprintf_bounded(Write write, void *context, s32 *remaining, const char *format, ...) {
    /* Four remaining eight-byte GPR slots precede the first stack argument. */
    void *arguments = (char *)__builtin_next_arg(format) - 4 * sizeof(u64);
    s32 result = loader_kprintf_core(write, context, *remaining, format, arguments);

    *remaining = (s32)((u32)*remaining - (u32)result);
    return result;
}

/* Prints to the serial port, with interrupts off. */
void loader_kprintf(const char *format, ...) {
    s32 context = 0;
    s32 were_on = loader_disable_interrupts();

    loader_kprintf_core(loader_kprintf_serial_putc, &context, 0xFFFFFFFF, format,
                        (char *)__builtin_next_arg(format) - 7 * sizeof(u64));
    if (were_on) {
        loader_enable_interrupts();
    }
}
