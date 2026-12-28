#pragma once

#include <cstdint>

namespace console {

using Cycles = uint64_t;

enum class CpuStatus : uint8_t {
    Ok = 0,
    IllegalOpcode,
    BadPort,
    Halted,
};

struct Flags {
    static constexpr uint8_t S  = 0x80;
    static constexpr uint8_t Z  = 0x40;
    static constexpr uint8_t H  = 0x10;
    static constexpr uint8_t PV = 0x04;
    static constexpr uint8_t N  = 0x02;
    static constexpr uint8_t C  = 0x01;
};

struct Registers {
    uint8_t  a = 0, f = 0;
    uint8_t  b = 0, c = 0;
    uint8_t  d = 0, e = 0;
    uint8_t  h = 0, l = 0;
    uint16_t sp = 0;
    uint16_t pc = 0;
    uint16_t ix = 0, iy = 0;
    uint8_t  a2 = 0, f2 = 0;
    uint8_t  b2 = 0, c2 = 0;
    uint8_t  d2 = 0, e2 = 0;
    uint8_t  h2 = 0, l2 = 0;
	uint8_t i = 0;        // регистр I (не используется)
    uint8_t r = 0;        // регистр R (не используется)
    uint8_t iff1 = 0;     // IFF1 (не используется)
    uint8_t iff2 = 0;     // IFF2 (не используется)
    uint8_t im = 0;       // режим прерываний (не используется)
};

} // namespace console
