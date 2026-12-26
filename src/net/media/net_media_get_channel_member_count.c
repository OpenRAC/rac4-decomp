/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct { char _p0[0x474]; s32 transport_handle; } Sess;
typedef struct { Sess *connection; u32 channel; u32 member_count; } Res;
extern s32 net_transport_api[];
extern s32 dme_map_transport_error(s32);
extern s32 net_media_get_session(Sess *, u32);

/* Fills `result` with the connection, the channel and the number of members of channel `channel`. Returns 0
   or an error code. */
s32 net_media_get_channel_member_count(Sess *conn, u32 channel, Res *result)
{
  s32 count = 0;
  s32 media;
  u32 a1v;
  if (result == 0)
  {
    return 0x17;
  }
  result->connection = conn;
  result->channel = channel;
 do { result->member_count = 0; if (conn == 0) { return 0x17; } media = net_media_get_session(conn, channel); a1v = channel & 0xFF; if (media == 0) { return 0x17; } } while (0);
  media = dme_map_transport_error(((s32 (*)(s32, u32, s32 *)) ((s32 *) net_transport_api[0])[0x1C])(conn->transport_handle, a1v, &count));
  result->member_count = count;
  return media;
}
