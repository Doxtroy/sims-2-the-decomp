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

extern u8 *data_0213f84c;
extern char data_02131cf4[]; /* "Movies/Alien" */
extern char data_02131d04[]; /* "Movies/RatFemale" */
extern char data_02131d18[]; /* "Movies/RatMale" */
extern char data_02131d28[]; /* "Movies/Sims1" */
extern C16 data_0211e854;
extern u8 data_0213ad78[];

/* Compiler intrinsic: with a constant size it is expanded inline as a byte pair loop. */
void *__memcpy(void *dst, const void *src, u32 size);

void func_020bc930(u8 *, u32, s32);
void func_02048fb0(Param *);
void func_0203cf38(s32);
void func_0203d190(s32, C16);
void func_02048d0c(void *, Param *);
u8 func_02048b68(void *, s32);

void func_02059010(u8 *arg0) {
    char path[64];
    Param p;

    func_020bc930(data_0213f84c, 5, 0);
    func_02048fb0(&p);
    switch (*(s32 *) (arg0 + 0x2c)) {
        case 0:
            __memcpy(path, data_02131cf4, 13);
            break;
        case 1:
            __memcpy(path, data_02131d04, 17);
            break;
        case 2:
            __memcpy(path, data_02131d18, 15);
            break;
        case 3:
            __memcpy(path, data_02131d28, 13);
            break;
    }
    func_0203cf38(3);
    func_0203d190(3, data_0211e854);
    p.f0  = &data_0211e854;
    p.f8  = 3;
    p.ff  = 0;
    p.f4  = path;
    p.fe  = 0;
    p.fd  = 0;
    p.fc  = 1;
    p.f10 = 1;
    func_02048d0c(data_0213ad78, &p);
    func_02048b68(data_0213ad78, 0);
}
