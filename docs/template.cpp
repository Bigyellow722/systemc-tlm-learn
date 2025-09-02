#define SC_INCLUDE_DYNAMIC_PROCESSES
#include "systemc"
#include "tlm.h"
#include "tlm_utils/simple_initiator_socket.h"
#include "tlm_utils/simple_target_socket.h"


SC_MODULE(Initiator) {
  SC_CTOR(Initiator);
  tlm_utils::simple_initiator_socket<Initiator> socket;
};

Initiator::SC_CTOR(Initiator) : socket("socket") {
  
}


SC_MODULE(Memory) {
  SC_CTOR(Memory);
  tlm_utils::simple_target_socket<Memory> socket;
};

Memory::SC_CTOR(Memory) : socket("socket") {
  
}

SC_MODULE(Top) {
  Initiator *hello;
  Memory* mem;

  SC_CTOR(Top) {
    hello = new Initiator("hello");
    mem = new Memory("mem");

    hello->socket.bind(mem->socket);
  }
};

int sc_main(int argc, char* argv[]) {
  Top top("top");
  sc_core::sc_start();
  return 0;
}
