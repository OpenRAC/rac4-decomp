/* cflags: @ee29 -O2 -G0 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/core.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
int sif_send_cmd_common(int arg0, int arg1, void * arg2, int arg3, int arg4, int arg5, int arg6);
/* Sends a SIF command from thread context. */
__int64 sceSifSendCmd(int command, void *packet, int packet_size, int extra, int remote_address, int extra_size)
{
  return sif_send_cmd_common(command, 0, packet, packet_size, extra, remote_address, extra_size);
}
