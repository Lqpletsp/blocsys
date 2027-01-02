#ifndef GLOBALS_HPP
#define GLOBALS_HPP
#include <stdint.h>
#include <vector>
enum class bits : uint8_t { LOW = 0, HIGH = 1 };
enum class alu_components { b_and, b_or, b_xor, b_not, add, sub, mult, div };
enum class idt : uint8_t { Null, SumOverflow, BusSizeMismatch, OutOfBounds };
enum class cycle_step : uint8_t { fetch, decode, execute, write_back };
enum class isa : uint8_t {
  // data movement
  loac_c,  // load accumulator from constant
  loac_r,  // load accumulator from register
  loac_ad, // load accumulator from address
  lor_ac,  // load register from accumulator
  load_ac, // load address (memory) from accumulator
  // logic operation
  andac_c,  // bitwise AND accumulator with constant
  andac_r,  // bitwise AND accumulator with register
  andac_ad, // bitwise AND accumulator with value at address
  xorac_r,  // bitwise XOR accumulator with register
  xorac_c,  // bitwise XOR accumulator with constant
  xorac_ad, // bitwise XOR accumulator with value at address
  orac_r,   // bitwise OR accumulator with register
  orac_c,   // bitwise OR accumulator with constant
  orac_ad,  // bitwise OR accumulator with value at address
  notac,    // bitwise NOT (invert) accumulator
  // arithmetic operation
  addac_r,  // add register to accumulator
  addac_c,  // add constant to accumulator
  addac_ad, // add value at address to accumulator
  minac_c,  // subtract constant from accumulator
  minac_r,  // subtract register from accumulator
  minac_ad, // subtract value at address from accumulator
  mltac_c,  // multiply accumulator by constant
  mltac_r,  // multiply accumulator by register
  mltac_ad, // multiply accumulator by value at address
  divac_c,  // divide accumulator by constant
  divac_r,  // divide accumulator by register
  divac_ad, // divide accumulator by value at address
};

#endif
