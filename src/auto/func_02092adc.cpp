/* compiler: 1.2/sp2p3 */
/* thunkobj: func_02092adc -> func_02092744 */
/* func_02092adc: this-adjusting thunk (this -= 76) of the override func_02092744 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_02092744(void);

struct ThunkB0_main_02092adc {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_02092adc {
    virtual void Target();
};
struct Thunk_main_02092adc : ThunkB0_main_02092adc, ThunkB1_main_02092adc {
    virtual void Key();
    void Target();
};

void Thunk_main_02092adc::Key() {}
