/* compiler: 1.2/sp2p3 */
/* thunkobj: func_02098e6c -> func_02098a04 */
/* func_02098e6c: this-adjusting thunk (this -= 76) of the override func_02098a04 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_02098a04(void);

struct ThunkB0_main_02098e6c {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_02098e6c {
    virtual void Target();
};
struct Thunk_main_02098e6c : ThunkB0_main_02098e6c, ThunkB1_main_02098e6c {
    virtual void Key();
    void Target();
};

void Thunk_main_02098e6c::Key() {}
