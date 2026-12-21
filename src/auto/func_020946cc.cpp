/* compiler: 1.2/sp2p3 */
/* thunkobj: func_020946cc -> func_020942e4 */
/* func_020946cc: this-adjusting thunk (this -= 76) of the override func_020942e4 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_020942e4(void);

struct ThunkB0_main_020946cc {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_020946cc {
    virtual void Target();
};
struct Thunk_main_020946cc : ThunkB0_main_020946cc, ThunkB1_main_020946cc {
    virtual void Key();
    void Target();
};

void Thunk_main_020946cc::Key() {}
