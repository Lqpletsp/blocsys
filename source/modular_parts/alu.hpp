#ifndef V_ALU_HPP
#define V_ALU_HPP
#include "basic_components.hpp"
#include "components_globals.h"
#include <array>
#include <cstdint>
namespace cpu_components {
class full_adder {
private:
  // out_r_ -> out result
  // out_c_ -> out carry
  net *in_A_, *in_B_, *in_C_, *out_R_, *out_C_;
  xor_gate xor1_, xor2_;
  and_gate and1_, and2_;
  or_gate or1_;
  net xor1_out_;
  net and1_out_;
  net and2_out_;
  net result_, carry_;

public:
  full_adder(net *in_A, net *in_B, net *in_C, net *out_r, net *out_c)
      : in_A_(in_A), in_B_(in_B), in_C_(in_C), out_R_(out_r), out_C_(out_c),
        xor1_out_(), and1_out_(), and2_out_(), result_(), carry_(),
        xor1_(in_A_, in_B_, &xor1_out_), xor2_(&xor1_out_, in_C_, &result_),
        and1_(in_A_, in_B_, &and1_out_), and2_(&xor1_out_, in_C_, &and2_out_),
        or1_(&and2_out_, &and1_out_, &carry_) {};
  void eval() {
    xor1_.eval();
    and1_.eval();
    xor2_.eval(); // sum
    and2_.eval();
    or1_.eval(); // carry
  }
};
class full_subtractor {
private:
  net *in_A_, *in_B_, *in_B_in_, *out_R_, *out_B_;
  xor_gate xor1_, xor2_;
  and_gate and1_, and2_;
  not_gate not1_, not2_;
  or_gate or1_;
  net xor1_out_, result_;
  net not1_out_, not2_out_;
  net and1_out_, and2_out_;

public:
  full_subtractor(net *in_A, net *in_B, net *in_B_in, net *out_r, net *out_b)
      : in_A_(in_A), in_B_(in_B), in_B_in_(in_B_in), out_R_(out_r),
        out_B_(out_b), xor1_(in_A_, in_B_, &xor1_out_),
        xor2_(in_A_, &xor1_out_, &result_), not1_(in_B_, &not1_out_),
        and1_(&not1_out_, in_B_in_, &and1_out_), not2_(&xor1_out_, &not2_out_),
        and2_(&not2_out_, in_A_, &and2_out_),
        or1_(&and2_out_, &and1_out_, out_B_) {};
  void eval() {
    xor1_.eval();
    xor2_.eval(); // difference
    not1_.eval();
    and1_.eval();
    not2_.eval();
    and2_.eval();
    or1_.eval(); // borrow
  }
};
class parallel_adder_8b {
private:
  bus *bus_in1_, *bus_in2_, *bus_out_;
  net *overflow_net_; // to put out overflow signals
  // Each inner array holds 5 nets: [0]=A, [1]=B, [2]=Carry (in), [3]=Sum,
  // [4]=Carry (out)
  std::array<std::array<net, 5>, 8> fa_nets_;
  std::array<full_adder, 8> full_adders_;

public:
  parallel_adder_8b(bus *bus_in1, bus *bus_in2, bus *bus_out, net *overflow_net)
      : bus_in1_(bus_in1), bus_in2_(bus_in2), bus_out_(bus_out),
        full_adders_{{
            full_adder(&fa_nets_[0][0], &fa_nets_[0][1], &fa_nets_[0][2],
                       &fa_nets_[0][3], &fa_nets_[0][4]),
            full_adder(&fa_nets_[1][0], &fa_nets_[1][1], &fa_nets_[1][2],
                       &fa_nets_[1][3], &fa_nets_[1][4]),
            full_adder(&fa_nets_[2][0], &fa_nets_[2][1], &fa_nets_[2][2],
                       &fa_nets_[2][3], &fa_nets_[2][4]),
            full_adder(&fa_nets_[3][0], &fa_nets_[3][1], &fa_nets_[3][2],
                       &fa_nets_[3][3], &fa_nets_[3][4]),
            full_adder(&fa_nets_[4][0], &fa_nets_[4][1], &fa_nets_[4][2],
                       &fa_nets_[4][3], &fa_nets_[4][4]),
            full_adder(&fa_nets_[5][0], &fa_nets_[5][1], &fa_nets_[5][2],
                       &fa_nets_[5][3], &fa_nets_[5][4]),
            full_adder(&fa_nets_[6][0], &fa_nets_[6][1], &fa_nets_[6][2],
                       &fa_nets_[6][3], &fa_nets_[6][4]),
            full_adder(&fa_nets_[7][0], &fa_nets_[7][1], &fa_nets_[7][2],
                       &fa_nets_[7][3], &fa_nets_[7][4]),
        }},
        overflow_net_(overflow_net) {};
  void eval() {
    if (bus_in1_->get_bus_size() != bus_in2_->get_bus_size()) {
      return;
    }
    fa_nets_[0][0].change_signal(bus_in1_->get_line(0)->get_signal());
    fa_nets_[0][1].change_signal(bus_in2_->get_line(0)->get_signal());
    fa_nets_[0][2].change_signal(bits::LOW);
    full_adders_[0].eval();
    bits A, B, Cin;
    for (size_t it = 1; it < bus_in1_->get_bus_size(); ++it) {
      A = bus_in1_->get_line(it)->get_signal();
      B = bus_in2_->get_line(it + 8)->get_signal();
      Cin = fa_nets_[it - 1][4].get_signal();
      fa_nets_[it][0].change_signal(A);
      fa_nets_[it][1].change_signal(B);
      fa_nets_[it][2].change_signal(Cin);
      full_adders_[it].eval();
      // store in output bus
      if (it < bus_out_->get_bus_size())
        bus_out_->change_line(it, fa_nets_[it][3].get_signal());
    }
    // bits::HIGH means overflow; bits::LOW means not overflow
    overflow_net_->change_signal(fa_nets_[7][4].get_signal());
  }
};
class parallell_subtractor_8b {
private:
  bus *bus_in1_, *bus_in2_, *bus_out_;
  net *overflow_net_; // to put out overflow signals
  // Each inner array holds 5 nets: [0]=A, [1]=B, [2]=Borrow (in),
  // [3]=Difference, [4]=Borrow (out)
  std::array<std::array<net, 5>, 8> fs_nets_;
  std::array<full_subtractor, 8> full_subtractors_;

public:
  parallell_subtractor_8b(bus *bus_in1, bus *bus_in2, bus *bus_out,
                          net *overflow_net)
      : bus_in1_(bus_in1), bus_in2_(bus_in2), bus_out_(bus_out),
        full_subtractors_{{
            full_subtractor(&fs_nets_[0][0], &fs_nets_[0][1], &fs_nets_[0][2],
                            &fs_nets_[0][3], &fs_nets_[0][4]),
            full_subtractor(&fs_nets_[1][0], &fs_nets_[1][1], &fs_nets_[1][2],
                            &fs_nets_[1][3], &fs_nets_[1][4]),
            full_subtractor(&fs_nets_[2][0], &fs_nets_[2][1], &fs_nets_[2][2],
                            &fs_nets_[2][3], &fs_nets_[2][4]),
            full_subtractor(&fs_nets_[3][0], &fs_nets_[3][1], &fs_nets_[3][2],
                            &fs_nets_[3][3], &fs_nets_[3][4]),
            full_subtractor(&fs_nets_[4][0], &fs_nets_[4][1], &fs_nets_[4][2],
                            &fs_nets_[4][3], &fs_nets_[4][4]),
            full_subtractor(&fs_nets_[5][0], &fs_nets_[5][1], &fs_nets_[5][2],
                            &fs_nets_[5][3], &fs_nets_[5][4]),
            full_subtractor(&fs_nets_[6][0], &fs_nets_[6][1], &fs_nets_[6][2],
                            &fs_nets_[6][3], &fs_nets_[6][4]),
            full_subtractor(&fs_nets_[7][0], &fs_nets_[7][1], &fs_nets_[7][2],
                            &fs_nets_[7][3], &fs_nets_[7][4]),
        }},
        overflow_net_(overflow_net) {}
  void eval() {
    if (bus_in1_->get_bus_size() != bus_in2_->get_bus_size()) {
      return;
    }
    fs_nets_[0][0].change_signal(bus_in1_->get_line(0)->get_signal());
    fs_nets_[0][1].change_signal(bus_in2_->get_line(0)->get_signal());
    fs_nets_[0][2].change_signal(bits::LOW);
    full_subtractors_[0].eval();
    bits A, B, Cin;
    for (size_t it = 1; it < bus_in1_->get_bus_size(); ++it) {
      A = bus_in1_->get_line(it)->get_signal();
      B = bus_in2_->get_line(it + 8)->get_signal();
      Cin = fs_nets_[it - 1][4].get_signal();
      fs_nets_[it][0].change_signal(A);
      fs_nets_[it][1].change_signal(B);
      fs_nets_[it][2].change_signal(Cin);
      full_subtractors_[it].eval();
      // store in output bus
      if (it < bus_out_->get_bus_size())
        bus_out_->change_line(it, fs_nets_[it][3].get_signal());
    }
    // bits::HIGH means overflow; bits::LOW means not overflow
    overflow_net_->change_signal(fs_nets_[7][4].get_signal());
  }
};
class logic_unit {
private:
  net *net_in1_, *net_in2_, *net_out_;
  and_gate and1;
  xor_gate xor1;
  not_gate not1;
  or_gate or1;

public:
  logic_unit(net *net_in1, net *net_in2, net *net_out)
      : net_in1_(net_in1), net_in2_(net_in2), net_out_(net_out),
        and1(net_in1_, net_in2_, net_out_), xor1(net_in1_, net_in2_, net_out_),
        not1(net_in1_, net_out_), or1(net_in1_, net_in2_, net_out_) {};
  void eval_and() { and1.eval(); }
  void eval_xor() { xor1.eval(); }
  void eval_not() { not1.eval(); }
  void eval_or() { or1.eval(); }
};
class arithmetic_logic_unit_8b {
private:
  bus *bus_in1_, *bus_in2_, *bus_out_;
  net *net_in1_, *net_in2_, *net_in3_; // 2^3 : 1; 8 (adder, subtractor,
                                       // logic(AND, OR, NOT, XOR)) 4 + 2 -> 6
  net *net_out_;                       // overflow signal
  parallel_adder_8b adder1;
  parallell_subtractor_8b subtractor1;
  logic_unit logic1;

public:
  arithmetic_logic_unit_8b(bus *bus_in1, bus *bus_in2, bus *bus_out,
                           net *net_in1, net *net_in2, net *net_in3,
                           net *net_out)
      : bus_in1_(bus_in1), bus_in2_(bus_in2), bus_out_(bus_out),
        net_in1_(net_in1), net_out_(net_out), net_in2_(net_in2),
        net_in3_(net_in3), adder1(bus_in1_, bus_in2, bus_out_, net_out_),
        subtractor1(bus_in1_, bus_in2, bus_out_, net_out_),
        logic1(bus_in1_->get_line(0), bus_in2_->get_line(0), net_out_) {};
  void eval() {
    uint8_t eval_val = (uint8_t)net_in3_->get_signal();
    eval_val |= ((uint8_t)net_in2_->get_signal()) << 1;
    eval_val |= ((uint8_t)net_in1_->get_signal()) << 2;
    switch (eval_val) { // decoder
    case 0b000: {
      // adder
      adder1.eval();
      break;
    }
    case 0b001: {
      // subtractor
      subtractor1.eval();
      break;
    }
    case 0b010: {
      // and
      logic1.eval_and();
      break;
    }
    case 0b011: {
      // or
      logic1.eval_or();
      break;
    }
    case 0b111: {
      // xor
      logic1.eval_xor();
      break;
    }
    case 0b110: {
      logic1.eval_not();
      break;
    }
    case 0b101: {
      break;
    }
    case 0b100: {
      break;
    }
    }
  }
};
} // namespace cpu_components
#endif