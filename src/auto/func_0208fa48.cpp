/* compiler: 1.2/sp2p3 */
/* thunkobj: func_0208fa48 -> func_0208f6bc */
/* func_0208fa48: this-adjusting thunk (this -= 32) of the override func_0208f6bc in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_0208f6bc(void);

struct ThunkB0_main_0208fa48 {
    virtual void Base0Key();
    char pad[28];
};
struct ThunkB1_main_0208fa48 {
    virtual void Target();
};
struct Thunk_main_0208fa48 : ThunkB0_main_0208fa48, ThunkB1_main_0208fa48 {
    virtual void Key();
    void Target();
};

void Thunk_main_0208fa48::Key() {}
