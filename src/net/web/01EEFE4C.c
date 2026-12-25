/* cflags: -fno-schedule-insns */
#include "net_configured_address.h"
extern void func_01EA7408();
extern void func_01EA7538();
extern void func_01EA8C08(void *, s64);

typedef union __attribute__((packed)) {
    u64 v;
    NetAddressWords words;
} Type1;

/* Calls three helpers, copies 8 bytes of a stack buffer through a temporary, and passes them to func_01EA8C08. */
void func_01EEFE4C(void) {
    Type1 buf;
    u8 sp10[0x20];
    Type1 tmp;

    func_01EA7408();
    func_01EA7538();
    func_01EA7D48(&buf.words.f0);
    tmp = buf;
    func_01EA8C08(sp10, tmp.v);
}
