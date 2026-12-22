/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

struct Data {
    u32 x0;
    char name[12];
    u8 rest[0xb0];
};

struct Entry {
    Data d;
    s32 timer;
};

class Alloc {};

struct EntryVec {
    Entry *data;
    u32 count, cap;

    Alloc get_alloc() const {
        return Alloc();
    }

    Entry *begin() {
        return data;
    }

    Entry *end() {
        return data + count;
    }

    void erase(u32 first, u32 last) {
        Alloc a = get_alloc();
        (void) a;
        count -= last - first;
    }

    void clear() {
        erase(0, count);
    }
};

extern "C" {
void func_020c87d4(const char *fmt, ...);
s32 func_021056d0(void (*cb)(void *));
void func_020fb9fc(s32);
void func_020c7e38(void *);
void func_020c85d8(void);

extern EntryVec data_0213fcec;
extern s32 data_0213fcc4;
extern volatile s32 data_0213fcb8;
extern s32 data_0213fcd4;
extern s32 data_0213fcac;
extern char data_02135b64[];
extern char data_02134d6c[];
extern char data_02135b48[];
extern char data_02135b34[];
extern char data_02135b18[];
extern char *data_02135670[];
extern char data_02135758[];
extern char data_02135760[];
extern char *data_02135698[23];
extern char data_02134d30[];

static inline void ChangeState(s32 s) {
    func_020c87d4(data_02135758, data_02135670[data_0213fcc4]);
    data_0213fcc4 = s;
    func_020c87d4(data_02135760, data_02135670[data_0213fcc4]);
}

s32 func_020c7c4c(void) {
    s32 r;
    s32 n;

    data_0213fcec.clear();
    data_0213fcc4 = 0;
    data_0213fcd4 = 0;
    func_020c87d4(data_02135b64, data_02134d6c, data_0213fcc4);
    data_0213fcb8 = 0x1c;
    data_0213fcd4 = 0;
    r             = func_021056d0(func_020c7e38);
    if (r != 2) {
        func_020c85d8();
        func_020c87d4(data_02135b48);
        func_020c87d4(data_02135b34, data_02134d6c,
                      (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r] : data_02134d30);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = r;
        }
        ChangeState(9);
        return 0;
    }
    n = data_0213fcac;
    while (data_0213fcb8 != 0x1d && data_0213fcd4 == 0 && n > 0) {
        func_020fb9fc(0x101d0);
        data_0213fcb8;
        n--;
    }
    if (data_0213fcd4 == 0) {
        ChangeState(3);
        return 1;
    }
    func_020c87d4(data_02135b18);
    return 0;
}
}
