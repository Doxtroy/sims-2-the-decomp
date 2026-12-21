/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func021083f8Buf {
    u8 *unk_00;
    u32 unk_04;
    s32 unk_08;
} Func021083f8Buf;

void *func_0210816c(void *, const void *, u32);

s32 func_021083f8(void *arg0, M2C_UNK arg1, s32 arg2) {
    Func021083f8Buf *buf = (Func021083f8Buf *) arg0;
    s32 pos;
    s32 len;
    u32 size;

    pos  = buf->unk_08;
    len  = arg2;
    size = buf->unk_04;
    if ((u32) (pos + len) > size) {
        len = size - pos;
    }
    func_0210816c(buf->unk_00 + pos, (const void *) arg1, len);
    buf->unk_08 = buf->unk_08 + len;
    return 1;
}
