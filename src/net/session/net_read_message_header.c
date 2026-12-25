/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_read_le16(void *, u16 *);
/* Splits the 16-bit message header at data into its type (top 5 bits) and length (low 11). */
void net_read_message_header(void *data, s32 *type, u16 *length)
{
  u16 header; dme_read_le16(data, &header); *type=header >> 11; *length=header & 0x7ff;
}
