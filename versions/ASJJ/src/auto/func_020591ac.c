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

extern u8 *data_0213f4b4;
extern char data_02131924[]; /* "Movies/Alien" */
extern char data_02131934[]; /* "Movies/RatFemale" */
extern char data_02131948[]; /* "Movies/RatMale" */
extern char data_02131958[]; /* "Movies/Sims1" */
extern C16 data_0211e4bc;
extern u8 data_0213a998[];

/* Compiler intrinsic: with a constant size it is expanded inline as a byte pair loop. */
void *__memcpy(void *dst, const void *src, u32 size);

void func_020bc52c(u8 *, u32, s32);
void func_0204903c(Param *);
void func_0203cfe4(s32);
void func_0203d23c(s32, C16);
void func_02048d98(void *, Param *);
u8 func_02048bf4(void *, s32);

void func_020591ac(u8 *arg0) {
    char path[64];
    Param p;

    func_020bc52c(data_0213f4b4, 5, 0);
    func_0204903c(&p);
    switch (*(s32 *) (arg0 + 0x2c)) {
        case 0:
            __memcpy(path, data_02131924, 13);
            break;
        case 1:
            __memcpy(path, data_02131934, 17);
            break;
        case 2:
            __memcpy(path, data_02131948, 15);
            break;
        case 3:
            __memcpy(path, data_02131958, 13);
            break;
    }
    func_0203cfe4(3);
    func_0203d23c(3, data_0211e4bc);
    p.f0  = &data_0211e4bc;
    p.f8  = 3;
    p.ff  = 0;
    p.f4  = path;
    p.fe  = 0;
    p.fd  = 0;
    p.fc  = 1;
    p.f10 = 1;
    func_02048d98(data_0213a998, &p);
    func_02048bf4(data_0213a998, 0);
}
