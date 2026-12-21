/* compiler: 1.2/sp2p3 */
/* thunkobj: func_02069138 -> func_0206675c */
/* func_02069138: this-adjusting thunk (this -= 36) of the override func_0206675c in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_0206675c(void);

struct ThunkB0_main_02069138 {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_main_02069138 {
    virtual void Target();
};
struct Thunk_main_02069138 : ThunkB0_main_02069138, ThunkB1_main_02069138 {
    virtual void Key();
    void Target();
};

void Thunk_main_02069138::Key() {}
