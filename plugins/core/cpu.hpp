#pragma once

#include "cpu_types.hpp"
#include "memory_bus.hpp"
#include "io_bus.hpp"

namespace console {

class CPU {
public:
    CPU(MemoryBus& mem, IoBus& io) : mem_(mem), io_(io) {}

    void   reset();
    Cycles step();
    Cycles stepUntil(Cycles target);

    void requestStop()      { stop_requested_ = true; }
    bool stopRequested() const { return stop_requested_; }
    void clearStopRequest() { stop_requested_ = false; }

    const Registers& regs() const { return r_; }
    Registers&       regs()       { return r_; }

    Cycles cycles() const { return cycles_; }
    void   setCycles(Cycles v) { cycles_ = v; }

    bool halted() const { return halted_; }
    CpuStatus lastStatus() const { return status_; }

private:
    MemoryBus& mem_;
    IoBus&     io_;

    Registers r_{};
    Cycles    cycles_ = 0;
    bool      halted_ = false;
    bool      stop_requested_ = false;
    CpuStatus status_ = CpuStatus::Ok;

    uint8_t  fetch8();
    uint16_t fetch16();

    uint16_t bc() const { return (uint16_t(r_.b) << 8) | r_.c; }
    uint16_t de() const { return (uint16_t(r_.d) << 8) | r_.e; }
    uint16_t hl() const { return (uint16_t(r_.h) << 8) | r_.l; }
    uint16_t af() const { return (uint16_t(r_.a) << 8) | r_.f; }
    void setBc(uint16_t v) { r_.b = uint8_t(v >> 8); r_.c = uint8_t(v); }
    void setDe(uint16_t v) { r_.d = uint8_t(v >> 8); r_.e = uint8_t(v); }
    void setHl(uint16_t v) { r_.h = uint8_t(v >> 8); r_.l = uint8_t(v); }
    void setAf(uint16_t v) { r_.a = uint8_t(v >> 8); r_.f = uint8_t(v); }

    void     push16(uint16_t v);
    uint16_t pop16();

    void setFlag(uint8_t mask, bool on);
    bool flag(uint8_t mask) const { return (r_.f & mask) != 0; }
    void setFlagsAdd(uint8_t a, uint8_t b, uint8_t carry);
    void setFlagsSub(uint8_t a, uint8_t b, uint8_t carry);

    Cycles executeOpcode(uint8_t op);
    Cycles executeCb(uint8_t op);
    Cycles executeEd(uint8_t op);
    Cycles executeDdFd(uint8_t prefix, uint8_t op);

    Cycles execLdir(bool backward);
    Cycles execOtir(uint16_t port, bool backward);
    Cycles execInir(uint16_t port, bool backward);

    bool cond(uint8_t cc) const;
};

} // namespace console
