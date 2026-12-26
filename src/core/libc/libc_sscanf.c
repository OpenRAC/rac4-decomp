/* cflags: -msplit-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_strlen(const char *);
extern s32 libc_svfscanf(void *, const char *, void *);
extern void *libc_impure_ptr[];
extern s32 libc_eofread(void);
typedef struct { char *read_pointer; s32 remaining_length; u8 p8[4]; s16 flags; u8 pe[2]; char *buffer_base; s32 buffer_size; u8 p18[8]; s32 (*read_function)(void); u8 p24[12]; s32 f30; u8 p34[16]; s32 f44; u8 p48[12]; void *reent_data; u8 p58[8]; } ScanStream;
/* Scans an input string through a temporary stream. */
s32 libc_sscanf(void *p, const char *fmt,...)
{
 ScanStream st; s32 n;
 st.flags=4; st.read_pointer=p; st.buffer_base=p;
 n=libc_strlen(p);
 st.read_function=libc_eofread; st.reent_data=libc_impure_ptr[0]; st.remaining_length=n; st.buffer_size=n; st.f30=0; st.f44=0;
 return libc_svfscanf(&st,fmt,(u8*)__builtin_next_arg(fmt)-0x30);
}
