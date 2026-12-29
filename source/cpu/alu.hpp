#ifndef ALU_HPP
#define ALU_HPP
#include "../globals.hpp"
#include "gates.hpp"
#include <cstddef>
#include <utility>
#include <vector>
namespace cpu_components {
class full_adder {
private:
  xor_gate xor1_, xor2_;
  and_gate and1_, and2_;
  or_gate or1_;

public:
  full_adder() : xor1_(), xor2_(), and1_(), and2_() {};
  std::pair<bits, bits> eval(bits A, bits B, bits C_in) {
    // std::pair[0] = sum; std::pair[1] = carry
    bits xor1_out = xor1_.eval(A, B);
    bits and1_out = and1_.eval(A, B);
    bits xor2_out = xor2_.eval(xor1_out, C_in);
    bits and2_out = and2_.eval(xor1_out, C_in);
    bits or1_out = or1_.eval(and2_out, and1_out);
    return {xor2_out, or1_out};
  }
};
class parallel_adder_nb {
private:
  size_t size_;
  std::vector<full_adder> full_adders;

public:
  parallel_adder_nb(size_t size) : size_(size), full_adders() {
    // size is in bits
    full_adders.resize(size);
  };
  std::pair<std::vector<bits>, bits> eval(std::vector<bits> bus_A,
                                          std::vector<bits> bus_B) {
    std::vector<bits> result;
    if (size_ != bus_A.size() || size_ != bus_B.size())
      return {result, bits::LOW};
    bits Carry_bit = bits::LOW;
    for (size_t idx = 0; idx < size_; ++idx) {
      auto [s, c] = full_adders[idx].eval(bus_A[idx], bus_B[idx], Carry_bit);
      result.push_back(s);
      Carry_bit = c;
    }
    return {result, Carry_bit};
  }
};
class arithmetic_logic_unit {
private:
  size_t component_quantity_, sys_bits_ = 2;
  std::vector<parallel_adder_nb> parallel_adders_;
  std::vector<and_gate> and_gates_;
  std::vector<or_gate> or_gates_;
  std::vector<xor_gate> xor_gates_;
  std::vector<not_gate> not_gates_;
  std::vector<bits> invert_bits(std::vector<bits> &bus_A) {
    not_gate not_gate__;
    for (size_t idx = 0; idx < bus_A.size(); ++idx) {
      bus_A.at(idx) = not_gate__.eval(bus_A.at(idx));
    }
    return bus_A;
  }

public:
  arithmetic_logic_unit(std::size_t component_quantity, size_t exp)
      : component_quantity_(component_quantity) {
    if (exp == 0)
      sys_bits_ = 1;
    else {
      for (std::size_t idx = 0; idx < exp - 1; ++idx) {
        sys_bits_ *= 2;
      }
    }
    and_gates_.resize(component_quantity_);
    or_gates_.resize(component_quantity_);
    xor_gates_.resize(component_quantity_);
    not_gates_.resize(component_quantity_);
    for (std::size_t c_idx = 0; c_idx < component_quantity; ++c_idx) {
      for (std::size_t b_idx = 0; b_idx < sys_bits_; ++b_idx) {
        parallel_adders_.push_back(parallel_adder_nb{sys_bits_});
      }
    }
  };
  std::pair<std::vector<bits>, std::vector<bits>> eval(std::vector<bits> bus_A,
                                                       std::vector<bits> bus_B,
                                                       alu_components component,
                                                       size_t component_idx) {
    std::vector<bits> result, flag_bits;
    flag_bits.resize(sys_bits_);
    bits flag;
    if (component_idx > component_quantity_ - 1 ||
        bus_A.size() != bus_B.size()) {
      return {result, flag_bits};
    }
    switch (component) {
    case alu_components::add:
      std::tie(result, flag) =
          parallel_adders_[component_idx].eval(bus_A, bus_B);
      if (flag == bits::HIGH)
        flag_bits.front() = bits::HIGH;
      break;
    case alu_components::sub: {
      std::tie(result, flag) =
          parallel_adders_[component_idx].eval(bus_A, invert_bits(bus_B));
      std::vector<bits> bin_one;
      bin_one.resize(bus_A.size());
      bin_one.front() = bits::HIGH;
      if (flag == bits::HIGH) {
        flag_bits.front() = bits::HIGH;
        if (flag_bits.size() > 1)
          flag_bits.at(1) = bits::HIGH;
      }
      std::tie(result, flag) =
          parallel_adders_[component_idx].eval(result, bin_one);
      break;
    }
    case alu_components::b_and: {
      for (size_t idx = 0; idx < bus_A.size(); ++idx) {
        result.push_back(
            and_gates_[component_idx].eval(bus_A[idx], bus_B[idx]));
      }
      break;
    }
    case alu_components::b_or: {
      for (size_t idx = 0; idx < bus_A.size(); ++idx) {
        result.push_back(or_gates_[component_idx].eval(bus_A[idx], bus_B[idx]));
      }
      break;
    }
    case alu_components::b_xor: {
      for (size_t idx = 0; idx < bus_A.size(); ++idx) {
        result.push_back(
            xor_gates_[component_idx].eval(bus_A[idx], bus_B[idx]));
      }
      break;
    }
    case alu_components::b_not: {
      for (size_t idx = 0; idx < bus_A.size(); ++idx) {
        result.push_back(not_gates_[component_idx].eval(bus_A[idx]));
      }
      break;
    }
    default:
      break;
    }
    return {result, flag_bits};
  }
};
} // namespace cpu_components
#endif