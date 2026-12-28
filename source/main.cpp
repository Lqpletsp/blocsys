#include "cpu/alu.hpp"
#include "globals.hpp"
#include <iostream>
void test_alu() {
  components::arithmetic_logic_unit alu(1, 3);
  std::vector<bits> vec1 = {bits::LOW, bits::LOW, bits::LOW, bits::LOW,
                            bits::LOW, bits::LOW, bits::LOW, bits::HIGH},
                    vec2 = {bits::LOW, bits::LOW, bits::LOW, bits::LOW,
                            bits::LOW, bits::LOW, bits::LOW, bits::HIGH};
  auto [result, flag] = alu.eval(vec1, vec2, alu_components::add, 0);
  std::cout << "eval complete: " << result.size() << " bits returned\n";
  for (size_t idx = 0; idx < result.size(); ++idx) {
    std::cout << (int)result[idx] << ' ';
  }
}
void test_full_adder(bits A, bits B, bits C_in) {
  components::full_adder fa{};
  auto [s, c] = fa.eval(A, B, C_in);
  std::cout << "sum: " << (int)s << " | carry: " << (int)c << '\n';
}
void test_parallel_adder(std::vector<bits> vec1, std::vector<bits> vec2) {
  components::parallel_adder_nb pa(8);
  auto [result, flag] = pa.eval(vec1, vec2);
  for (size_t idx = 0; idx < result.size(); ++idx) {
    std::cout << (int)result[idx] << ' ';
  }
  std::cout << " | flag: " << (int)flag << ' ';
}
int main(int argc, char *argv[]) {
  std::vector<bits> vec1 = {bits::HIGH, bits::LOW, bits::LOW, bits::LOW,
                            bits::LOW,  bits::LOW, bits::LOW, bits::LOW},
                    vec2 = {bits::HIGH, bits::LOW, bits::LOW, bits::LOW,
                            bits::LOW,  bits::LOW, bits::LOW, bits::LOW};
  test_parallel_adder(vec1, vec2);
  return 0;
}