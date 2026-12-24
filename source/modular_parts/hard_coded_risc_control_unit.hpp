#ifndef HARD_CODED_RISC_CONTROL_UNIT_HPP
#define HARD_CODED_RISC_CONTROL_UNIT_HPP
#include "alu.hpp"
#include "basic_components.hpp"
#include "memory.hpp"
#include <stdint.h>
namespace cpu_components {
class hc_risc_control_unit {
  enum class step : uint8_t { fetch, decode, execution, write_back };
  enum class isa : uint8_t {
    // loac -> load accumulator
    // lofac -> load from accumulator
    // c -> constant, r -> register
    loac_c,
    loac_r,
    loac_a,
    lofac_a,
    lofac_r,
    add_r,
    add_c,
    min_r,
    min_c,
  };
  step current_;
  bus *address_bus_, *data_bus1_, *data_bus2_, *data_bus3_;
  net *control_bus_; // not a bus
  memory_components::gated_latch overflow_flag_, zero_flag_;
  memory_components::register_nb accumulator_, program_counter_,
      instruction_register_, memory_data_register_, memory_address_register_;
  memory_components::dynamic_ram *dram_; // dynamic random access memory
  cpu_components::arithmetic_logic_unit_8b *alu_;

public:
  hc_risc_control_unit(bus *address_bus, bus *data_bus1, bus *data_bus2,
                       bus *data_bus3, net *control_bus,
                       memory_components::dynamic_ram *dram,
                       cpu_components::arithmetic_logic_unit_8b *alu)
      : dram_(dram), address_bus_(address_bus), data_bus1_(data_bus1),
        data_bus2_(data_bus2), data_bus3_(data_bus3), control_bus_(control_bus),
        current_(step::fetch), overflow_flag_(control_bus_),
        zero_flag_(control_bus_), accumulator_(16, control_bus_, data_bus1_),
        program_counter_(16, control_bus_, data_bus1_),
        // most whole instructions are 3 bytes (<instruction><arg1>)
        // instruction_register_ size = 2 * 8 = 16 bits
        instruction_register_(16, control_bus_, data_bus1_),
        memory_address_register_(16, control_bus_, data_bus1_),
        memory_data_register_(16, control_bus_, data_bus1_), alu_(alu) {};
  void eval() {
    switch (current_) {
    case step::fetch: {
      for (size_t idx = 0; idx < address_bus_->get_bus_size(); ++idx) {
        // extract ram address
        address_bus_->change_line(idx,
                                  program_counter_.get_data_nth_latch(idx));
      }
      dram_->get_data();
      // data bus populated
      control_bus_->change_signal(bits::HIGH);
      instruction_register_.eval(0);
      // data in IR changed to [<opcode><garbage>]
      // now we need to increment the value in PC
      program_counter_.get_data();
      data_bus2_->change_line(data_bus2_->get_bus_size() - 2, bits::HIGH);

      for (size_t idx = 0; idx < address_bus_->get_bus_size(); ++idx) {
        // extract ram address
        address_bus_->change_line(idx,
                                  program_counter_.get_data_nth_latch(idx));
      }
      dram_->get_data();
      // data bus populated
      control_bus_->change_signal(bits::HIGH);
      instruction_register_.eval(1);
      // data in IR changed to [<opcode><operand>]
      break;
    }
    case step::decode: {
    }
    case step::execution:
    case step::write_back:
      break;
    }
  }
};
} // namespace cpu_components
#endif