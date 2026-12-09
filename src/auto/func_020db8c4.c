/* compiler: 1.2/sp3 */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
extern u32 data_02142ec8;
extern u32 data_02142ecc;
void func_020fd2e4(s32, s32);
typedef struct {
    u8 pad[0x78];
    s32 type;
    u8 pad2[0xc];
    s32 b;
    s32 c;
    s32 a;
} Obj;
s32 func_020db8c4(Obj *p) {
    u16 m16;
    u8 m8;
    int new_var;
    s32 a;
    s32 b;
    s32 c;
    s32 i;
    m16 = data_02142ec8;
    b   = -1;
    m8  = data_02142ecc;
    c   = -1;
    a   = -1;
    for (i = 0; m8 != 0; m8 >>= 1) {
        if (m8 & 1) {
            a = i;
            break;
        }
        i++;
    }

    for (i = 0; m16 != 0; m16 >>= 1) {
        if (m16 & 1) {
            b = i++;
            break;
        }
        i++;
    }

    if (p->type == 2) {
        for (; m16 != 0; m16 >>= 1) {
            if (m16 & 1) {
                c = i;
                break;
            }
            i++;
        }
    }
    if (((a < 0) || (b < 0)) || ((p->type == 2) && (c < 0))) {
        return 0;
    }
    new_var = 1 << b;
    data_02142ecc &= ~(1 << a);
    p->a = a;
    data_02142ec8 &= ~new_var;
    p->b = b;
    func_020fd2e4(new_var, 0);
    if (p->type == 2) {
        data_02142ec8 &= ~(1 << c);
        p->c = c;
        func_020fd2e4(1 << c, 0);
    }
    return 1;
}
