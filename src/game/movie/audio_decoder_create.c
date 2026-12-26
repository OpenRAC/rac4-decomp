/* cflags:  -Wuninitialized */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
int snd_send_sync_command_3b(unsigned int arg0, int arg1, int arg2, unsigned int arg3, int arg4, unsigned int arg5);
/* Initializes the audio decoder with its ring buffer and type, picks the sound buffer size by
   type and allocates it. Returns 0 if the allocation fails. */
int audio_decoder_create(_DWORD *decoder, int buffer, int buffer_size, int type)
{
  int sound_buffer;
  decoder[13] = buffer;
  decoder[16] = buffer_size;
  *decoder = 0;
  decoder[1] = type;
  decoder[12] = 0;
  decoder[14] = 0;
  decoder[15] = 0;
  decoder[17] = 0;
  decoder[20] = 0;
  decoder[22] = 0;
  decoder[23] = 0;
  if (type == 2)
  {
    decoder[19] = 24576;
  }
  else
    if (type == 3)
  {
    decoder[19] = 1024;
  }
  else
  {
    decoder[19] = 49152;
  }
  sound_buffer = snd_send_sync_command_3b((int) decoder[19], 4096, 1024, 0, 5, (int) decoder[1]);
  decoder[18] = sound_buffer;
  if (sound_buffer < 0)
    return 0;
  return 1;
}
