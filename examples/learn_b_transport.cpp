#define SC_INCLUDE_DYNAMIC_PROCESSES
#include "systemc"
#include "tlm.h"
#include "tlm_utils/simple_initiator_socket.h"
#include "tlm_utils/simple_target_socket.h"

SC_MODULE(Initiator) {
  SC_CTOR(Initiator);
  tlm_utils::simple_initiator_socket<Initiator> socket;
  void thread_process();
};

Initiator::SC_CTOR(Initiator) : socket("socket") {
  SC_THREAD(thread_process);
}

void Initiator::thread_process() {
  tlm::tlm_generic_payload *trans = new tlm::tlm_generic_payload;
  sc_core::sc_time delay = sc_core::sc_time(10, sc_core::SC_NS);

  for (int i = 0; i < 128; i += 4) {
    int data;
    tlm::tlm_command cmd = static_cast<tlm::tlm_command>(rand() % 2);
    if (cmd == tlm::TLM_WRITE_COMMAND) {
      data = 0xff000000 | i;
    }

    trans->set_command(cmd);
    trans->set_address(i);
    trans->set_data_ptr(reinterpret_cast<unsigned char *>(&data));
    trans->set_data_length(sizeof(int));
    trans->set_streaming_width(4);
    trans->set_byte_enable_ptr(0);
    trans->set_dmi_allowed(false);
    trans->set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

    socket->b_transport(*trans, delay);
    if (trans->is_response_error()) {
      char txt[100];
      sprintf(txt, "Error from b_tansport, response status = %s",
              trans->get_response_string().c_str());
      SC_REPORT_ERROR("TLM-2", txt);
    }
    std::cout << "trans = { " << (cmd ? 'W' : 'R') << ", " << std::hex << i
    << " } , data = " << std::hex << data << " at time " << sc_core::sc_time_stamp()
    << " delay = " << delay << std::endl;
  }
}


SC_MODULE(Memory) {
  SC_CTOR(Memory);
  tlm_utils::simple_target_socket<Memory> socket;
  enum { MEM_SIZE = 256 };
  const sc_core::sc_time LATENCY;
  int mem[MEM_SIZE];
  virtual void b_transport(tlm::tlm_generic_payload& trans, sc_core::sc_time& delay);
};

Memory::SC_CTOR(Memory) : socket("socket"), LATENCY(10, sc_core::SC_NS) {
  socket.register_b_transport(this, &Memory::b_transport);
  memset(mem, 0, 256 * 4);
}

void Memory::b_transport(tlm::tlm_generic_payload &trans,
                         sc_core::sc_time& delay) {
  tlm::tlm_command cmd = trans.get_command();
  sc_dt::uint64 adr = trans.get_address() / 4;
  unsigned char *ptr = trans.get_data_ptr();
  unsigned int len = trans.get_data_length();
  unsigned char *byt = trans.get_byte_enable_ptr();
  unsigned int wid = trans.get_streaming_width();

  if (adr >= sc_dt::uint64(MEM_SIZE)) {
    trans.set_response_status(tlm::TLM_ADDRESS_ERROR_RESPONSE);
    return;
  }
  if (byt != 0) {
    trans.set_response_status(tlm::TLM_BYTE_ENABLE_ERROR_RESPONSE);
    return;
  }
  if (len > 4 || wid < len) {
    trans.set_response_status(tlm::TLM_BURST_ERROR_RESPONSE);
    return;
  }

  if (cmd == tlm::TLM_READ_COMMAND)
    memcpy(ptr, &mem[adr], len);
  else if (cmd == tlm::TLM_WRITE_COMMAND)
    memcpy(&mem[adr], ptr, len);

  wait(delay);

  trans.set_response_status(tlm::TLM_OK_RESPONSE);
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
