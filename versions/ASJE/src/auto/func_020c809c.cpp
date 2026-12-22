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
void func_020c8c24(const char *fmt, ...);
s32 func_02105aa8(void (*cb)(void *));
void func_020fbdd4(s32);
void func_020c8288(void *);
void func_020c8a28(void);

extern EntryVec data_02140084;
extern s32 data_0214005c;
extern volatile s32 data_02140050;
extern s32 data_0214006c;
extern s32 data_02140044;
extern char data_02135f38[];
extern char data_02135140[];
extern char data_02135f1c[];
extern char data_02135f08[];
extern char data_02135eec[];
extern char *data_02135a44[];
extern char data_02135b2c[];
extern char data_02135b34[];
extern char *data_02135a6c[23];
extern char data_02135104[];

static inline void ChangeState(s32 s) {
    func_020c8c24(data_02135b2c, data_02135a44[data_0214005c]);
    data_0214005c = s;
    func_020c8c24(data_02135b34, data_02135a44[data_0214005c]);
}

s32 func_020c809c(void) {
    s32 r;
    s32 n;

    data_02140084.clear();
    data_0214005c = 0;
    data_0214006c = 0;
    func_020c8c24(data_02135f38, data_02135140, data_0214005c);
    data_02140050 = 0x1c;
    data_0214006c = 0;
    r             = func_02105aa8(func_020c8288);
    if (r != 2) {
        func_020c8a28();
        func_020c8c24(data_02135f1c);
        func_020c8c24(data_02135f08, data_02135140,
                      (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r] : data_02135104);
        if (data_0214005c != 9) {
            data_0214006c = r;
        }
        ChangeState(9);
        return 0;
    }
    n = data_02140044;
    while (data_02140050 != 0x1d && data_0214006c == 0 && n > 0) {
        func_020fbdd4(0x101d0);
        data_02140050;
        n--;
    }
    if (data_0214006c == 0) {
        ChangeState(3);
        return 1;
    }
    func_020c8c24(data_02135eec);
    return 0;
}
}
