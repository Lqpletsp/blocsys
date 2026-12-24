#ifndef RAM_HPP
#define RAM_HPP
#include "basic_components.hpp"
#include "components_globals.h"
#include <vector>
namespace memory_components {
class gated_latch {
private:
  cpu_components::net *write_enable_, data_net_;
  cpu_components::and_gate and1_, and2_, and3_;
  cpu_components::not_gate not1_, not2_;
  cpu_components::or_gate or1_;
  cpu_components::net not1_out_, not2_out_;
  cpu_components::net and1_out_, and2_out_, and3_out_;
  cpu_components::net or1_out_;

public:
  gated_latch(cpu_components::net *write_enable)
      // to make it such that it takes pointer as a parameter
      : write_enable_(write_enable), data_net_(), not1_out_(), not2_out_(),
        and1_out_(), and2_out_(), or1_out_(), and3_out_(),
        and1_(&data_net_, write_enable_, &and1_out_),
        not1_(&data_net_, &not1_out_),
        and2_(&not1_out_, write_enable_, &and2_out_),
        not2_(&and2_out_, &not2_out_), or1_(&and1_out_, &and3_out_, &or1_out_),
        and3_(&not2_out_, &or1_out_, &and3_out_) {};
  void eval() {
    and1_.eval();
    not1_.eval();
    and2_.eval();
    not2_.eval();
    or1_.eval();
    and3_.eval();
  }
  cpu_components::bits get_data_stored() { return and3_out_.get_signal(); }

  void set_data_net(cpu_components::bits bit) { data_net_.change_signal(bit); }
};
class register_nb {
private:
  cpu_components::net *write_enable_;
  std::vector<gated_latch> gated_latches_;
  size_t register_size_, bus_out_size_;
  cpu_components::bus *bus_out_;

public:
  register_nb(size_t size, cpu_components::net *write_enable,
              cpu_components::bus *bus_out)
      : write_enable_(write_enable), bus_out_(bus_out), register_size_(size) {
    gated_latches_.resize(size);
    for (size_t idx = 0; idx < register_size_; ++idx) {
      gated_latches_.at(idx) = gated_latch{write_enable_};
    }
    bus_out_size_ = bus_out_->get_bus_size();
  };
  void eval(size_t pos) {
    // pos indicates a specific part of the register
    // pos | range
    // 0   | [0, 7]
    // 1   | [8, 15]
    // 2   | [16, 23], and so on
    if (write_enable_->get_signal() == cpu_components::bits::LOW)
      return;
    size_t total_it = 8 * (pos + 1) - 1;
    total_it = (total_it > register_size_) ? register_size_ : total_it;
    for (size_t idx = pos * 8; idx < total_it; ++idx) {
      cpu_components::bits bus_line;
      if (bus_out_size_ < idx)
        bus_line = bus_out_->get_line(idx % register_size_)->get_signal();
      else
        bus_line = bus_out_->get_line(idx)->get_signal();
      if (bus_line == gated_latches_.at(idx).get_data_stored())
        continue;
      gated_latches_.at(idx).set_data_net(bus_line);
      gated_latches_.at(idx).eval();
    }
  }
  void get_data() {
    size_t total_it =
        (register_size_ > bus_out_size_) ? bus_out_size_ : register_size_;
    for (size_t idx = 0; idx < total_it; ++idx) {
      bus_out_->change_line(idx, gated_latches_.at(idx).get_data_stored());
    }
  }
  void set_write_enable_net(cpu_components::bits bit) {
    write_enable_->change_signal(bit);
  }
  cpu_components::bits get_data_nth_latch(size_t n) {
    if (n > register_size_)
      return cpu_components::bits::LOW;
    return gated_latches_.at(n).get_data_stored();
  }
};
class dynamic_ram {
private:
  std::vector<cpu_components::bits> container_;
  size_t container_size_;
  cpu_components::bus *address_bus_, *data_bus_;
  cpu_components::net *write_enable_;

public:
  dynamic_ram(cpu_components::bus *address_bus, cpu_components::bus *data_bus,
              cpu_components::net *write_enable, size_t size)
      : address_bus_(address_bus), data_bus_(data_bus),
        write_enable_(write_enable), container_size_(size) {
    container_.resize(container_size_);
  };
  void get_data() {
    size_t address_bus_size = address_bus_->get_bus_size(), idx = 0;
    uint16_t ram_address;
    if (address_bus_size > sizeof(ram_address) * 8)
      return;
    while (idx < address_bus_size) {
      ram_address |=
          ((uint8_t)address_bus_->get_line(idx)->get_signal() << idx);
      ++idx;
    }
    size_t it_total =
        (data_bus_->get_bus_size() > 8) ? 8 : data_bus_->get_bus_size();
    if (ram_address + (it_total - 1) > container_size_ - 1 ||
        data_bus_->get_bus_size() != data_bus_->get_bus_size())
      return;
    for (size_t i = 0; i < it_total; ++i) {
      data_bus_->change_line(0, container_[ram_address + i]);
    }
  }
};
} // namespace memory_components
#endif