#include <systemc.h>

SC_MODULE(HelloWorld) {
    SC_CTOR(HelloWorld) {
        SC_THREAD(main_thread);
    }

    void main_thread() {
        std::cout << "Hello, SystemC World!" << std::endl;
    }
};

int sc_main(int argc, char* argv[]) {
    HelloWorld hello("hello");
    sc_start();
    return 0;
}
