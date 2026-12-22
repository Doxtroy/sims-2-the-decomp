/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    C16 *f0;
    char *f4;
    s32 f8;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 f10;
    u8 pad[0x33];
} Param;

extern u8 *data_0213f98c;
extern char data_02131e34[]; /* "Movies/Alien" */
extern char data_02131e44[]; /* "Movies/RatFemale" */
extern char data_02131e58[]; /* "Movies/RatMale" */
extern char data_02131e68[]; /* "Movies/Sims1" */
extern C16 data_0211e990;
extern u8 data_0213aeb8[];

/* Compiler intrinsic: with a constant size it is expanded inline as a byte pair loop. */
void *__memcpy(void *dst, const void *src, u32 size);

void func_020bc9f8(u8 *, u32, s32);
void func_02049028(Param *);
void func_0203cfb0(s32);
void func_0203d208(s32, C16);
void func_02048d84(void *, Param *);
u8 func_02048be0(void *, s32);

void func_02059088(u8 *arg0) {
    char path[64];
    Param p;

    func_020bc9f8(data_0213f98c, 5, 0);
    func_02049028(&p);
    switch (*(s32 *) (arg0 + 0x2c)) {
        case 0:
            __memcpy(path, data_02131e34, 13);
            break;
        case 1:
            __memcpy(path, data_02131e44, 17);
            break;
        case 2:
            __memcpy(path, data_02131e58, 15);
            break;
        case 3:
            __memcpy(path, data_02131e68, 13);
            break;
    }
    func_0203cfb0(3);
    func_0203d208(3, data_0211e990);
    p.f0  = &data_0211e990;
    p.f8  = 3;
    p.ff  = 0;
    p.f4  = path;
    p.fe  = 0;
    p.fd  = 0;
    p.fc  = 1;
    p.f10 = 1;
    func_02048d84(data_0213aeb8, &p);
    func_02048be0(data_0213aeb8, 0);
}
