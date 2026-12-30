#ifndef RISC_CONTROL_UNIT_HPP
#define RISC_CONTROL_UNIT_HPP
#include "../memory.hpp"
#include "alu.hpp"
#include "gates.hpp"
class risc_control_unit {
private:
  cpu_components::arithmetic_logic_unit alu_;
  memory_components::register_nb program_counter_, instruction_register_,
      memory_address_register_, memory_data_register_;
};
#endif