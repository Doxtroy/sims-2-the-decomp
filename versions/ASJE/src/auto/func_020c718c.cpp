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
s32 func_02105708(void (*cb)(void *));
s32 func_02106d04(void (*cb)(void *));
s32 func_02105b9c(void (*cb)(void *));
void func_020fbdd4(s32);
void func_020c5a98(void *);
void func_020c7ea0(void *);
void func_020c7dfc(void *);
void func_020c79b8(void *);
s32 func_020c809c(void);
s32 func_020c717c(void);
void func_020c712c(s32);
s32 func_020c7aec(void);
char *func_020c8bfc(s32);
void func_020c7014(s32);
s32 func_020c7a5c(u32);
s32 func_020c7780(void);

extern EntryVec data_02140084;
extern s32 data_0214005c;
extern volatile s32 data_02140050;
extern s32 data_0214006c;
extern s32 data_02140044;
extern u32 data_02140068;
extern char data_02135ba8[];
extern char data_02136398[];
extern char data_02135204[];
extern char data_02136384[];
extern char data_02135bc4[];
extern char data_021366ac[];
extern char data_021358d8[];
extern char data_02136698[];
extern char data_02135bd4[];
extern char data_02136724[];
extern char data_02135360[];
extern char data_0213670c[];
extern char data_021366f8[];
extern char data_021366dc[];
extern char data_021366c0[];
extern char data_0213614c[];
extern char data_02135948[];
extern char data_02136138[];
extern char data_0213620c[];
extern char data_02135498[];
extern char data_021361f4[];
extern char data_021361e0[];
extern char data_021361c4[];
extern char data_021361a8[];
extern char data_02135bec[];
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

static inline s32 EndScan(void) {
    s32 r;
    s32 n;

    if (data_0214005c != 2) {
        return 1;
    }
    ChangeState(3);
    func_020c8c24(data_02136398, data_02135204, data_0214005c);
    data_02140050 = 0x16;
    data_0214006c = 0;
    r             = func_02105708(func_020c5a98);
    if (r == 0) {
        return 1;
    }
    if (r != 2) {
        func_020c8c24(data_02136384, data_02135204,
                      (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r] : data_02135104);
        if (data_0214005c != 9) {
            data_0214006c = r;
        }
        return 0;
    }
    n = data_02140044;
    while (data_02140050 != 0x17 && data_0214006c == 0 && n > 0) {
        func_020fbdd4(0x101d0);
        data_02140050;
        n--;
    }
    return data_0214006c == 0;
}

static inline s32 EndDataSharing(void) {
    s32 r;

    func_020c8c24(data_021366ac, data_021358d8);
    data_02140050 = 0x26;
    if (data_0214005c != 6) {
        return 0;
    }
    ChangeState(3);
    r = func_02106d04(func_020c7ea0);
    if (r != 0) {
        func_020c8c24(data_02136698, data_021358d8,
                      (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r] : data_02135104);
        if (data_0214005c != 9) {
            data_0214006c = r;
        }
        return 0;
    }
    return 1;
}

static inline s32 EndChild(void) {
    s32 r;

    func_020c8c24(data_02136724, data_02135360, func_020c717c());
    data_0214006c = 0;
    data_02140050 = 0xe;
    func_020c712c(3);
    r = func_02105b9c(func_020c7dfc);
    if (r == 0) {
        return func_020c7aec();
    }
    if (r != 2) {
        func_020c8c24(data_0213670c);
        func_020c8c24(data_021366f8, data_02135360, func_020c8bfc(r));
        func_020c7014(r);
        return 0;
    }
    func_020c7a5c(0xf);
    if (data_0214006c == 0) {
        func_020c8c24(data_021366dc);
        return func_020c7aec();
    }
    func_020c8c24(data_021366c0);
    return 0;
}

static inline s32 EndKeySharing(void) {
    s32 r;

    func_020c8c24(data_0213614c, data_02135948);
    data_02140050 = 0x12;
    r             = func_02106d04(func_020c7ea0);
    if (r != 0) {
        func_020c8c24(data_02136138, data_02135948,
                      (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r] : data_02135104);
        if (data_0214005c != 9) {
            data_0214006c = r;
        }
        ChangeState(9);
        return 0;
    }
    return 1;
}

static inline s32 EndParent(void) {
    s32 r;

    func_020c8c24(data_0213620c, data_02135498, func_020c717c());
    data_02140050 = 0x14;
    data_0214006c = 0;
    func_020c712c(3);
    r = func_02105b9c(func_020c79b8);
    if (r == 0) {
        return func_020c7780();
    }
    if (r != 2) {
        func_020c8c24(data_021361f4);
        func_020c8c24(data_021361e0, data_02135498, func_020c8bfc(r));
        func_020c7014(r);
        return 0;
    }
    func_020c7a5c(0x15);
    if (data_0214006c == 0) {
        func_020c8c24(data_021361c4);
        return func_020c7780();
    }
    func_020c8c24(data_021361a8);
    return 0;
}

s32 func_020c718c(void) {
    if (data_0214005c == 1) {
        func_020c8c24(data_02135ba8);
        return 1;
    }
    data_02140084.clear();
    if (data_0214005c == 2) {
        return EndScan();
    }
    if (data_0214005c != 6 && data_0214005c != 5 && data_0214005c != 4) {
        func_020c8c24(data_02135bc4);
        return func_020c809c();
    }
    switch (data_02140068) {
        case 3:
            return EndDataSharing();
        case 1:
        case 5:
            func_020c8c24(data_02135bd4);
            return EndChild();
        case 2:
            return EndKeySharing();
        case 0:
        case 4:
            return EndParent();
    }
    func_020c8c24(data_02135bec);
    return 0;
}
}
