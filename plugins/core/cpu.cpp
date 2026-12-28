#include "cpu.hpp"

namespace console {

void CPU::reset() {
    r_ = Registers{};
    cycles_ = 0;
    halted_ = false;
    stop_requested_ = false;
    status_ = CpuStatus::Ok;
}

uint8_t CPU::fetch8() {
    uint8_t v = mem_.read(r_.pc);
    ++r_.pc;
    return v;
}

uint16_t CPU::fetch16() {
    uint8_t lo = fetch8();
    uint8_t hi = fetch8();
    return uint16_t(lo) | (uint16_t(hi) << 8);
}

void CPU::push16(uint16_t v) {
    r_.sp -= 1; mem_.write(r_.sp, uint8_t(v >> 8));
    r_.sp -= 1; mem_.write(r_.sp, uint8_t(v & 0xFF));
}

uint16_t CPU::pop16() {
    uint8_t lo = mem_.read(r_.sp); r_.sp += 1;
    uint8_t hi = mem_.read(r_.sp); r_.sp += 1;
    return uint16_t(lo) | (uint16_t(hi) << 8);
}

void CPU::setFlag(uint8_t mask, bool on) {
    if (on) r_.f |= mask;
    else    r_.f &= uint8_t(~mask);
}

void CPU::setFlagsAdd(uint8_t a, uint8_t b, uint8_t carry) {
    uint16_t sum = uint16_t(a) + b + carry;
    uint8_t res = uint8_t(sum);
    setFlag(Flags::C, sum > 0xFF);
    setFlag(Flags::N, false);
    setFlag(Flags::H, ((a & 0x0F) + (b & 0x0F) + carry) > 0x0F);
    setFlag(Flags::S, (res & 0x80) != 0);
    setFlag(Flags::Z, res == 0);
    bool ov = ((~(a ^ b)) & (a ^ res) & 0x80) != 0;
    setFlag(Flags::PV, ov);
}

void CPU::setFlagsSub(uint8_t a, uint8_t b, uint8_t carry) {
    int16_t diff = int16_t(a) - int16_t(b) - int16_t(carry);
    uint8_t res = uint8_t(diff);
    setFlag(Flags::C, diff < 0);
    setFlag(Flags::N, true);
    setFlag(Flags::H, (int16_t(a & 0x0F) - int16_t(b & 0x0F) - int16_t(carry)) < 0);
    setFlag(Flags::S, (res & 0x80) != 0);
    setFlag(Flags::Z, res == 0);
    bool ov = ((a ^ b) & (a ^ res) & 0x80) != 0;
    setFlag(Flags::PV, ov);
}

bool CPU::cond(uint8_t cc) const {
    switch (cc & 0x07) {
        case 0: return !flag(Flags::Z);
        case 1: return  flag(Flags::Z);
        case 2: return !flag(Flags::C);
        case 3: return  flag(Flags::C);
        case 4: return !flag(Flags::PV);
        case 5: return  flag(Flags::PV);
        case 6: return !flag(Flags::S);
        case 7: return  flag(Flags::S);
    }
    return false;
}

Cycles CPU::step() {
    if (halted_) return 4;
    status_ = CpuStatus::Ok;
    uint8_t op = fetch8();
    Cycles t = executeOpcode(op);
    cycles_ += t;
    return t;
}

Cycles CPU::stepUntil(Cycles target) {
    Cycles executed = 0;
    while (cycles_ < target && !stop_requested_) {
        executed += step();
    }
    return executed;
}

Cycles CPU::executeOpcode(uint8_t op) {
    switch (op) {
        case 0x00: return 4;                 // NOP
        case 0x76: halted_ = true; return 4; // HALT
        default: break;
    }
    status_ = CpuStatus::IllegalOpcode;
    return 4;
}

Cycles CPU::executeCb(uint8_t op) { (void)op; return 8; }
Cycles CPU::executeEd(uint8_t op) { (void)op; return 8; }
Cycles CPU::executeDdFd(uint8_t prefix, uint8_t op) { (void)prefix; (void)op; return 8; }

Cycles CPU::execLdir(bool backward) {
    uint8_t v = mem_.read(hl());
    mem_.write(de(), v);
    if (backward) { setHl(hl() - 1); setDe(de() - 1); }
    else          { setHl(hl() + 1); setDe(de() + 1); }
    setBc(bc() - 1);
    setFlag(Flags::H, false);
    setFlag(Flags::N, false);
    setFlag(Flags::PV, bc() != 0);
    if (bc() != 0) { r_.pc -= 2; return 21; }
    return 16;
}

Cycles CPU::execOtir(uint16_t port, bool backward) {
    uint8_t v = mem_.read(hl());
    io_.out(port, v);
    if (backward) setHl(hl() - 1);
    else          setHl(hl() + 1);
    r_.b -= 1;
    setFlag(Flags::Z, r_.b == 0);
    setFlag(Flags::N, true);
    if (r_.b != 0) { r_.pc -= 2; return 21; }
    return 16;
}

Cycles CPU::execInir(uint16_t port, bool backward) {
    uint8_t v = io_.in(port);
    mem_.write(hl(), v);
    if (backward) setHl(hl() - 1);
    else          setHl(hl() + 1);
    r_.b -= 1;
    setFlag(Flags::Z, r_.b == 0);
    setFlag(Flags::N, true);
    if (r_.b != 0) { r_.pc -= 2; return 21; }
    return 16;
}

} // namespace console
