#include "cpu/alu.hpp"
#include "globals.hpp"
#include "memory.hpp"
#include <iostream>
void test_alu(std::vector<bits> bus1, std::vector<bits> bus2) {
  cpu_components::arithmetic_logic_unit alu(1, 3);
  auto [result, flag] = alu.eval(bus1, bus2, alu_components::add, 0);
  std::cout << "eval complete: " << result.size() << " bits returned\n";
  for (size_t idx = 0; idx < result.size(); ++idx) {
    std::cout << (int)result[idx] << ' ';
  }
}
void test_full_adder(bits A, bits B, bits C_in) {
  cpu_components::full_adder fa{};
  auto [s, c] = fa.eval(A, B, C_in);
  std::cout << "sum: " << (int)s << " | carry: " << (int)c << '\n';
}
void test_parallel_adder(std::vector<bits> bus1, std::vector<bits> bus2) {
  cpu_components::parallel_adder_nb pa(8);
  auto [result, flag] = pa.eval(bus1, bus2);
  for (size_t idx = 0; idx < result.size(); ++idx) {
    std::cout << (int)result[idx] << ' ';
  }
  std::cout << " | flag: " << (int)flag << ' ';
}
void test_full_subtractor(std::vector<bits> bus1, std::vector<bits> bus2) {
  cpu_components::arithmetic_logic_unit alu(1, 3);
  auto [result, flag] = alu.eval(bus1, bus2, alu_components::sub, 0);
  for (size_t idx = 0; idx < result.size(); ++idx) {
    std::cout << (int)result[idx] << ' ';
  }
  std::cout << "flag id: " << (int)flag << '\n';
}
void test_gated_latch(bits data, bits write_enable) {
  memory_components::gated_latch gl{};
  bits old_data = gl.get_data();
  gl.set_data(data, write_enable);
  bits new_data = gl.get_data();
  std::cout << "new: " << (int)new_data << " | old: " << (int)old_data << '\n';
}
void test_registers(std::vector<bits> bus1) {
  memory_components::register_nb re{8};
  if (bus1.size() != re.get_register_size()) {
    std::cout << "size mismatch\n";
  }
  re.set_latches(bus1);
  auto v = re.get_latches_data();
  std::cout << "latch size: " << v.size() << '\n';
  std::cout << "data: ";
  for (std::size_t it = 0; it < re.get_register_size(); ++it) {
    std::cout << (int)v.at(it) << ' ';
  }
  std::cout << "\nliteral data: ";
  auto x = re.get_literal_latches_data();
  std::cout << x << std::endl;
}
void tests() {
  // sending bits in the little endian form
  std::vector<bits> vec1 = {bits::LOW, bits::LOW, bits::LOW, bits::LOW,
                            bits::LOW, bits::LOW, bits::LOW, bits::HIGH},
                    vec2 = {bits::LOW, bits::LOW, bits::LOW,  bits::LOW,
                            bits::LOW, bits::LOW, bits::HIGH, bits::HIGH};
  test_registers(vec1);
}
int main(int argc, char *argv[]) {
  tests();
  return 0;
}