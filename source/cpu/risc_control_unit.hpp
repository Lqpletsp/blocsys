#ifndef RISC_CONTROL_UNIT_HPP
#define RISC_CONTROL_UNIT_HPP
#include "../memory.hpp"
#include "alu.hpp"
class risc_control_unit {
private:
  std::size_t step_ = 0, registers_size_, sys_bits_;
  cpu_components::arithmetic_logic_unit alu_;
  memory_components::register_nb program_counter_, instruction_register_,
      memory_address_register_, memory_data_register_;
  memory_components::register_nb e_flag, accumulator_;
  memory_components::dynamic_random_access_memory *dram_;

  void write_flag_register_for_error(idt x) {
    for (std::size_t idx = 0; idx < registers_size_; ++idx) {
      bits bit = (((uint8_t)x >> idx) & 1) ? bits::HIGH : bits::LOW;
      e_flag.set_latch(bit, idx);
    }
  };

public:
  risc_control_unit(memory_components::dynamic_random_access_memory *dram,
                    std::size_t component_quantity, std::size_t sys_bits,
                    std::size_t registers_size)
      : dram_(dram), registers_size_(registers_size), sys_bits_(sys_bits),
        alu_(component_quantity, sys_bits_), program_counter_(registers_size_),
        instruction_register_(registers_size_),
        memory_address_register_(registers_size_),
        memory_data_register_(registers_size_), e_flag(registers_size_),
        accumulator_(registers_size_) {};
  void eval() {
    for (;;) {
      switch ((cycle_step)step_) {
      case cycle_step::fetch: {
        long ram_address = program_counter_.get_literal_latches_data();
        std::vector<bits> data_chunk = dram_->get_data(ram_address);
        data_chunk = dram_->get_amount_data(ram_address, registers_size_);
        if (data_chunk.empty()) {
          write_flag_register_for_error(idt::OutOfBounds);
          continue;
        }
        instruction_register_.set_latches(data_chunk);
        std::vector<bits> vec1 = program_counter_.get_latches_data();
        std::vector<bits> vec2;
        for (size_t idx = 0; idx < sys_bits_; ++idx) {
          vec2.push_back(((registers_size_ >> idx) & 1) ? bits::HIGH
                                                        : bits::LOW);
        }
        auto [s, flag] = alu_.eval(vec1, vec2, alu_components::add, 0);
        write_flag_register_for_error(flag);
        program_counter_.set_latches(s);
        break;
      };
      case cycle_step::decode: {
        // Instruction Register: [<arg1><instruction>] (each element inverse)
        break;
      };
      case cycle_step::execute: {
      }
      case cycle_step::write_back: {
      }
      };

      step_ = (++step_) % 4;
    }
  }
};
#endif
