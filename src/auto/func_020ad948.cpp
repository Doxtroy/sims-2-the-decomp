/* compiler: 1.2/sp2p3 */
/* thunkobj: func_020ad948 -> func_020acd24 */
/* func_020ad948: this-adjusting thunk (this -= 36) of the override func_020acd24 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_020acd24(void);

struct ThunkB0_main_020ad948 {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_main_020ad948 {
    virtual void Target();
};
struct Thunk_main_020ad948 : ThunkB0_main_020ad948, ThunkB1_main_020ad948 {
    virtual void Key();
    void Target();
};

void Thunk_main_020ad948::Key() {}
