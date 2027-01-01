#ifndef MEMORY_HPP
#define MEMORY_HPP
#include "cpu/gates.hpp"
#include "globals.hpp"
#include <cstddef>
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
  register_nb(size_t size) : register_size_(size) {
    for (std::size_t idx = 0; idx < register_size_; ++idx) {
      gated_latches_.push_back(gated_latch{});
    }
  }
  void set_latch(bits data, std::size_t latch_index) {
    if (latch_index > register_size_)
      return;
    if (gated_latches_.at(latch_index).get_data() == data)
      return;
    gated_latches_.at(latch_index).set_data(data, bits::HIGH);
  }
  void set_latches(std::vector<bits> data) {
    std::size_t it_count =
        (data.size() >= register_size_) ? register_size_ : data.size();
    for (std::size_t idx = 0; idx < it_count; ++idx) {
      if (gated_latches_.at(idx).get_data() == data.at(idx)) {
        continue;
      }
      gated_latches_.at(idx).set_data(data.at(idx), bits::HIGH);
    }
  }
  bits get_latch_data(std::size_t latch_index) {
    if (latch_index > register_size_)
      return bits::LOW;
    return gated_latches_.at(latch_index).get_data();
  }
  std::vector<bits> get_latches_data() {
    std::vector<bits> register_data;
    for (std::size_t idx = 0; idx < register_size_; ++idx) {
      register_data.push_back(gated_latches_.at(idx).get_data());
    }
    return register_data;
  }
  long get_literal_latches_data() {
    long rtr_data;
    for (std::size_t idx = register_size_; idx >= 0; --idx) {
      // because of the little endian format
      rtr_data |= (rtr_data << 1 | (long)gated_latches_.at(idx).get_data());
    }
    return rtr_data;
  }
  std::size_t get_register_size() { return register_size_; }
};
class dynamic_random_access_memory {
private:
  std::vector<bits> container_;
  std::size_t ram_size_;
  std::size_t return_quantity_;

public:
  dynamic_random_access_memory(std::size_t return_quantity)
      : return_quantity_(return_quantity) {};
  std::vector<bits> get_data(long address) {
    std::vector<bits> data_vec;
    if (address + return_quantity_ <= ram_size_ - 1) {
      for (size_t idx = 0; idx < return_quantity_; ++idx) {
        data_vec.push_back(container_.at(idx));
      }
    }
    return data_vec; // empty data vector if out of bounds
  }
  std::vector<bits> get_amount_data(long address,
                                    std::size_t return_quantity__) {
    std::vector<bits> data_vec;
    if (address + return_quantity__ <= ram_size_ - 1) {
      for (size_t idx = 0; idx < return_quantity__; ++idx) {
        data_vec.push_back(container_.at(idx));
      }
    }
    return data_vec; // empty data vector if out of bounds
  }
  std::size_t get_ram_size() { return ram_size_; }
};
} // namespace memory_components
#endif
