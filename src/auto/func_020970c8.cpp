/* compiler: 1.2/sp2p3 */
/* thunkobj: func_020970c8 -> func_02097030 */
/* func_020970c8: this-adjusting thunk (this -= 76) of the override func_02097030 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_02097030(void);

struct ThunkB0_main_020970c8 {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_020970c8 {
    virtual void Target();
};
struct Thunk_main_020970c8 : ThunkB0_main_020970c8, ThunkB1_main_020970c8 {
    virtual void Key();
    void Target();
};

void Thunk_main_020970c8::Key() {}
