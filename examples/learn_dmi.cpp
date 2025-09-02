#define SC_INCLUDE_DYNAMIC_PROCESSES
#include "systemc"
#include "tlm.h"
#include "tlm_utils/simple_initiator_socket.h"
#include "tlm_utils/simple_target_socket.h"


struct Initiator: sc_core::sc_module {
  Initiator(sc_core::sc_module_name name);
  tlm_utils::simple_initiator_socket<Initiator> socket;
  void thread_process();
  tlm::tlm_dmi dmi_data;
};

Initiator::Initiator(sc_core::sc_module_name name) : socket("socket") {
  dmi_data.init();
  SC_THREAD(thread_process);
}

void Initiator::thread_process() {
  tlm::tlm_generic_payload *trans = new tlm::tlm_generic_payload;
  sc_core::sc_time delay = sc_core::sc_time(10, sc_core::SC_NS);
  bool dmi_ptr_valid = socket->get_direct_mem_ptr(*trans, dmi_data);

  for (int i = 0; i < 128; i += 4) {
    int data;
    tlm::tlm_command cmd = static_cast<tlm::tlm_command>(rand() % 2);
    if (cmd == tlm::TLM_WRITE_COMMAND) {
      data = 0xff000000 | i;
      assert(dmi_data.is_read_allowed());
      memcpy(dmi_data.get_dmi_ptr() + i, &data, 4);
      wait(dmi_data.get_write_latency());
    } else if (cmd == tlm::TLM_READ_COMMAND) {
      assert(dmi_data.is_read_allowed());
      memcpy(&data, dmi_data.get_dmi_ptr() + i, 4);
      wait(dmi_data.get_read_latency());
    }

    std::cout << "DMI   = { " << (cmd ? 'W' : 'R') << ", " << std::hex << i
    << " } , data = " << std::hex << data << " at time " << sc_core::sc_time_stamp() << std::endl;
  }
}


SC_MODULE(Memory) {
  SC_CTOR(Memory);
  tlm_utils::simple_target_socket<Memory> socket;
  sc_core::sc_time LATENCY;
  enum { MEM_SIZE = 256 };
  int mem[MEM_SIZE];
  virtual bool get_direct_mem_ptr(tlm::tlm_generic_payload & trans,
                                  tlm::tlm_dmi& dmi_data);
};

Memory::SC_CTOR(Memory) : socket("socket"), LATENCY(10, sc_core::SC_NS) {
  socket.register_get_direct_mem_ptr(this, &Memory::get_direct_mem_ptr);
  memset(mem, 0, 4 * MEM_SIZE);
}


bool Memory::get_direct_mem_ptr(tlm::tlm_generic_payload &trans,
                                tlm::tlm_dmi &dmi_data) {
  dmi_data.allow_read_write();
  dmi_data.set_dmi_ptr(reinterpret_cast<unsigned char *>(&mem[0]));
  dmi_data.set_start_address(0);
  dmi_data.set_end_address(MEM_SIZE * 4 - 1);
  dmi_data.set_read_latency(LATENCY);
  dmi_data.set_write_latency(LATENCY);
  return true;
}


SC_MODULE(Top) {
  Initiator* hello;
  Memory* mem;
  SC_CTOR(Top) {
    hello = new Initiator("hello");
    mem = new Memory("memory");

    hello->socket.bind(mem->socket);
  }
};

int sc_main(int argc, char *argv[]) {
  Top top("top");
  sc_core::sc_start();
  return 0;
}

