#ifndef GATES_HPP
#define GATES_HPP
#include "../globals.hpp"
namespace cpu_components {
class and_gate {
public:
  bits eval(bits A, bits B) { return (bits)((uint8_t)A & (uint8_t)B); }
};
class or_gate {
public:
  bits eval(bits A, bits B) { return (bits)((uint8_t)A | (uint8_t)B); }
};
class not_gate {
public:
  bits eval(bits A) { return (bits)(!(uint8_t)A); }
};
class xor_gate {
public:
  bits eval(bits A, bits B) { return (bits)(!(uint8_t)A ^ !(uint8_t)B); }
};
} // namespace cpu_components
#endif