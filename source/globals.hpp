#ifndef GLOBALS_HPP
#define GLOBALS_HPP
#include <stdint.h>
#include <vector>
enum class bits : uint8_t { LOW = 0, HIGH = 1 };
enum class alu_components { b_and, b_or, b_xor, b_not, add, sub, mult, div };
#endif