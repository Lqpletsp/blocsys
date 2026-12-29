#ifndef MEMORY_HPP
#define MEMORY_HPP
#include "cpu/gates.hpp"
#include "globals.hpp"
namespace memory_components {
class gated_latch {
private:
  cpu_components::not_gate not1_, not2_;
  cpu_components::and_gate and1_, and2_, and3_;
  cpu_components::or_gate or1_;
  bits data_ = bits::LOW;

public:
  void set_data(bits data, bits write_enable) {
    bits and1_out = and1_.eval(data, write_enable);
    bits not1_out = not1_.eval(data);
    bits and2_out = and2_.eval(not1_out, write_enable);
    bits not2_out = not2_.eval(and2_out);
    bits or1_out = or1_.eval(and1_out, data_);
    data_ = and3_.eval(or1_out, not2_out);
  }
  bits get_data() { return data_; }
};
class register_nb {
private:
  std::vector<gated_latch> gated_latches_;
  std::size_t register_size_;

public:
  void set_latch(bits data, std::size_t latch_index) {
    if (latch_index > register_size_)
      return;
    gated_latches_.at(latch_index).set_data(data, bits::HIGH);
  }
  bits get_latch_data(std::size_t latch_index) {
    if (latch_index > register_size_)
      return bits::LOW;
    return gated_latches_.at(latch_index).get_data();
  }
  std::size_t get_register_size() { return register_size_; }
};
} // namespace memory_components
#endif