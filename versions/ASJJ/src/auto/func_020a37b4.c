/* compiler: 1.2/sp2p3 */
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct E {
    u8 pad[0xe];
    u8 b;
    u8 pad2[5];
} E;
typedef struct S {
    s32 f0;
    u16 h4;
    u16 h6;
    u16 h8;
    u8 pad[0x62];
    u16 h6c;
    u16 h6e;
    u16 h70;
    u16 pad72;
    s32 f74;
    s32 f78;
    s32 f7c;
    s32 f80;
    s32 f84;
    u8 pad88[0x10];
    u8 b98;
} S;
void *func_020468a0();
void *func_02046894();
void func_02046398();
void func_020bb824();
extern S *data_0213e218;
extern void *data_0213e214;
extern char data_02124b90;
extern u8 *data_0213df5c;

void func_020a37b4(s32 arg0, u8 arg1) {
    u8 i;
    s32 z;
    data_0213e218 = func_020468a0(0x9c, 3, 4);
    func_02046398(data_0213e218, 0, 0x9c);
    data_0213e214 = func_02046894(0x1000, 3, 4);
    func_02046398(data_0213e214, 0, 0x1000);
    data_0213e218->f0 = arg0;
    func_020bb824((u8 *) data_0213e218->f0 + 0x1a4, 1, &data_02124b90, 8, 0, 0);
    data_0213e218->b98 = arg1;
    data_0213e218->f84 = *(s32 *) (data_0213df5c + 0x4000 + 0x69c);
    z                  = 0;
    data_0213e218->f74 = z;
    data_0213e218->h70 = 3;
    data_0213e218->h6c = 0x40;
    data_0213e218->h6e = z;
    data_0213e218->f78 = z;
    data_0213e218->h6  = z;
    data_0213e218->h8  = (data_0213e218->f80 + 1) * 5;
    data_0213e218->f7c = 0xf;
    for (i = 0; i < 0x10; i++) {
        ((u8 *) data_0213e218 + i * 6)[0xe] = z;
    }
    data_0213e218->f80 = z;
    data_0213e218->f7c = 0x1e;
    data_0213e218->h4  = 0x38;
}
