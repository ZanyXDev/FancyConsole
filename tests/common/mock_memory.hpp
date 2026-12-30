#pragma once

#include "memory_bus.hpp"

#include <array>
#include <cstdint>

namespace console::test {

class MockMemory : public MemoryBus {
public:
    MockMemory() { data_.fill(0); }

    uint8_t read(uint16_t addr) override {
        ++read_count_;
        last_read_addr_ = addr;
        return data_[addr];
    }

    void write(uint16_t addr, uint8_t value) override {
        ++write_count_;
        last_write_addr_ = addr;
        last_write_value_ = value;
        data_[addr] = value;
    }

    std::array<uint8_t, 65536>& data() { return data_; }
    const std::array<uint8_t, 65536>& data() const { return data_; }

    uint64_t readCount() const { return read_count_; }
    uint64_t writeCount() const { return write_count_; }
    uint16_t lastReadAddr() const { return last_read_addr_; }
    uint16_t lastWriteAddr() const { return last_write_addr_; }
    uint8_t lastWriteValue() const { return last_write_value_; }

    void resetCounters() {
        read_count_ = 0;
        write_count_ = 0;
        last_read_addr_ = 0;
        last_write_addr_ = 0;
        last_write_value_ = 0;
    }

private:
    std::array<uint8_t, 65536> data_{};
    uint64_t read_count_ = 0;
    uint64_t write_count_ = 0;
    uint16_t last_read_addr_ = 0;
    uint16_t last_write_addr_ = 0;
    uint8_t  last_write_value_ = 0;
};

} // namespace console::test
