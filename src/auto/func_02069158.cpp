/* compiler: 1.2/sp2p3 */
/* thunkobj: func_02069158 -> func_020667a4 */
/* func_02069158: this-adjusting thunk (this -= 36) of the override func_020667a4 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_020667a4(void);

struct ThunkB0_main_02069158 {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_main_02069158 {
    virtual void Target();
};
struct Thunk_main_02069158 : ThunkB0_main_02069158, ThunkB1_main_02069158 {
    virtual void Key();
    void Target();
};

void Thunk_main_02069158::Key() {}
