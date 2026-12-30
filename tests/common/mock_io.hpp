#pragma once

#include "io_bus.hpp"

#include <array>
#include <cstdint>

namespace console::test {

class MockIo : public IoBus {
public:
    MockIo() { ports_.fill(0); }

    uint8_t in(uint16_t port) override {
        ++in_count_;
        last_in_port_ = port;
        return ports_[port];
    }

    void out(uint16_t port, uint8_t value) override {
        ++out_count_;
        last_out_port_ = port;
        last_out_value_ = value;
        ports_[port] = value;
    }

    std::array<uint8_t, 65536>& ports() { return ports_; }
    const std::array<uint8_t, 65536>& ports() const { return ports_; }

    uint64_t inCount() const { return in_count_; }
    uint64_t outCount() const { return out_count_; }
    uint16_t lastInPort() const { return last_in_port_; }
    uint16_t lastOutPort() const { return last_out_port_; }
    uint8_t lastOutValue() const { return last_out_value_; }

    void resetCounters() {
        in_count_ = 0;
        out_count_ = 0;
        last_in_port_ = 0;
        last_out_port_ = 0;
        last_out_value_ = 0;
    }

private:
    std::array<uint8_t, 65536> ports_{};
    uint64_t in_count_ = 0;
    uint64_t out_count_ = 0;
    uint16_t last_in_port_ = 0;
    uint16_t last_out_port_ = 0;
    uint8_t  last_out_value_ = 0;
};

} // namespace console::test
