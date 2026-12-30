#include "test_memory.hpp"

#include "mock_memory.hpp"
#include "mock_io.hpp"

#include <QTest>

using namespace console;
using namespace console::test;

// ---------------------------------------------------------------- readWrite

void TestMemory::readWrite_data() {
    QTest::addColumn<uint16_t>("addr");
    QTest::addColumn<uint8_t>("value");

    QTest::newRow("0x0000") << uint16_t(0x0000) << uint8_t(0x00);
    QTest::newRow("0x0001") << uint16_t(0x0001) << uint8_t(0x01);
    QTest::newRow("0x1234") << uint16_t(0x1234) << uint8_t(0xAB);
    QTest::newRow("0x7FFF") << uint16_t(0x7FFF) << uint8_t(0x7F);
    QTest::newRow("0x8000") << uint16_t(0x8000) << uint8_t(0x80);
    QTest::newRow("0xFFFF") << uint16_t(0xFFFF) << uint8_t(0xFF);
}

void TestMemory::readWrite() {
    QFETCH(uint16_t, addr);
    QFETCH(uint8_t, value);

    MockMemory mem;

    mem.write(addr, value);
    QCOMPARE(mem.read(addr), value);
}

// ---------------------------------------------------------------- readCount

void TestMemory::readCount_data() {
    QTest::addColumn<int>("reads");
    QTest::addColumn<quint64>("expectedCount");

    QTest::newRow("0 reads")  << 0 << quint64(0);
    QTest::newRow("1 read")   << 1 << quint64(1);
    QTest::newRow("5 reads")  << 5 << quint64(5);
    QTest::newRow("10 reads") << 10 << quint64(10);
}

void TestMemory::readCount() {
    QFETCH(int, reads);
    QFETCH(quint64, expectedCount);

    MockMemory mem;
    mem.resetCounters();

    for (int i = 0; i < reads; ++i) {
        mem.read(uint16_t(i));
    }

    QCOMPARE(mem.readCount(), expectedCount);
}

// ---------------------------------------------------------------- writeCount

void TestMemory::writeCount_data() {
    QTest::addColumn<int>("writes");
    QTest::addColumn<quint64>("expectedCount");

    QTest::newRow("0 writes")  << 0 << quint64(0);
    QTest::newRow("1 write")   << 1 << quint64(1);
    QTest::newRow("5 writes")  << 5 << quint64(5);
    QTest::newRow("10 writes") << 10 << quint64(10);
}

void TestMemory::writeCount() {
    QFETCH(int, writes);
    QFETCH(quint64, expectedCount);

    MockMemory mem;
    mem.resetCounters();

    for (int i = 0; i < writes; ++i) {
        mem.write(uint16_t(i), uint8_t(i));
    }

    QCOMPARE(mem.writeCount(), expectedCount);
}

// ---------------------------------------------------------------- lastAddr

void TestMemory::lastAddr_data() {
    QTest::addColumn<uint16_t>("writeAddr");
    QTest::addColumn<uint16_t>("readAddr");
    QTest::addColumn<uint8_t>("value");

    QTest::newRow("0x0000") << uint16_t(0x0000) << uint16_t(0x0000) << uint8_t(0xAA);
    QTest::newRow("0x1234") << uint16_t(0x1234) << uint16_t(0x5678) << uint8_t(0xBB);
    QTest::newRow("0xFFFF") << uint16_t(0xFFFF) << uint16_t(0x0001) << uint8_t(0xCC);
}

void TestMemory::lastAddr() {
    QFETCH(uint16_t, writeAddr);
    QFETCH(uint16_t, readAddr);
    QFETCH(uint8_t, value);

    MockMemory mem;

    mem.write(writeAddr, value);
    QCOMPARE(mem.lastWriteAddr(), writeAddr);
    QCOMPARE(mem.lastWriteValue(), value);

    mem.read(readAddr);
    QCOMPARE(mem.lastReadAddr(), readAddr);
}

// ---------------------------------------------------------------- resetCounters

void TestMemory::resetCounters_data() {
    QTest::addColumn<int>("reads");
    QTest::addColumn<int>("writes");

    QTest::newRow("0/0")   << 0 << 0;
    QTest::newRow("1/1")   << 1 << 1;
    QTest::newRow("5/10")  << 5 << 10;
    QTest::newRow("10/5")  << 10 << 5;
}

void TestMemory::resetCounters() {
    QFETCH(int, reads);
    QFETCH(int, writes);

    MockMemory mem;

    for (int i = 0; i < reads; ++i) {
        mem.read(uint16_t(i));
    }
    for (int i = 0; i < writes; ++i) {
        mem.write(uint16_t(i), uint8_t(i));
    }

    QCOMPARE(mem.readCount(), quint64(reads));
    QCOMPARE(mem.writeCount(), quint64(writes));

    mem.resetCounters();

    QCOMPARE(mem.readCount(), quint64(0));
    QCOMPARE(mem.writeCount(), quint64(0));
    QCOMPARE(mem.lastReadAddr(), uint16_t(0));
    QCOMPARE(mem.lastWriteAddr(), uint16_t(0));
    QCOMPARE(mem.lastWriteValue(), uint8_t(0));
}

// ---------------------------------------------------------------- boundary

void TestMemory::boundary_data() {
    QTest::addColumn<uint16_t>("addr");

    QTest::newRow("min") << uint16_t(0x0000);
    QTest::newRow("0x0001") << uint16_t(0x0001);
    QTest::newRow("0x7FFF") << uint16_t(0x7FFF);
    QTest::newRow("0x8000") << uint16_t(0x8000);
    QTest::newRow("0xFFFE") << uint16_t(0xFFFE);
    QTest::newRow("max") << uint16_t(0xFFFF);
}

void TestMemory::boundary() {
    QFETCH(uint16_t, addr);

    MockMemory mem;
    const uint8_t value = 0x5A;

    mem.write(addr, value);
    QCOMPARE(mem.read(addr), value);
}

// ---------------------------------------------------------------- fill

void TestMemory::fill_data() {
    QTest::addColumn<uint8_t>("value");

    QTest::newRow("0x00") << uint8_t(0x00);
    QTest::newRow("0x01") << uint8_t(0x01);
    QTest::newRow("0x7F") << uint8_t(0x7F);
    QTest::newRow("0x80") << uint8_t(0x80);
    QTest::newRow("0xFF") << uint8_t(0xFF);
}

void TestMemory::fill() {
    QFETCH(uint8_t, value);

    MockMemory mem;
    mem.data().fill(value);

    for (size_t i = 0; i < mem.data().size(); ++i) {
        QCOMPARE(mem.data()[i], value);
    }
}

// ---------------------------------------------------------------- IoBus

void TestMemory::ioInOut_data() {
    QTest::addColumn<uint16_t>("port");
    QTest::addColumn<uint8_t>("value");

    QTest::newRow("0x0000") << uint16_t(0x0000) << uint8_t(0xAA);
    QTest::newRow("0x0010") << uint16_t(0x0010) << uint8_t(0xBB);
    QTest::newRow("0x1234") << uint16_t(0x1234) << uint8_t(0xCC);
    QTest::newRow("0xFFFF") << uint16_t(0xFFFF) << uint8_t(0xDD);
}

void TestMemory::ioInOut() {
    QFETCH(uint16_t, port);
    QFETCH(uint8_t, value);

    MockIo io;

    io.out(port, value);
    QCOMPARE(io.in(port), value);
    QCOMPARE(io.lastOutPort(), port);
    QCOMPARE(io.lastOutValue(), value);
}

void TestMemory::ioInCount_data() {
    QTest::addColumn<int>("reads");
    QTest::addColumn<quint64>("expectedCount");

    QTest::newRow("0") << 0 << quint64(0);
    QTest::newRow("1") << 1 << quint64(1);
    QTest::newRow("5") << 5 << quint64(5);
}

void TestMemory::ioInCount() {
    QFETCH(int, reads);
    QFETCH(quint64, expectedCount);

    MockIo io;
    io.resetCounters();

    for (int i = 0; i < reads; ++i) {
        io.in(uint16_t(i));
    }

    QCOMPARE(io.inCount(), expectedCount);
}

void TestMemory::ioOutCount_data() {
    QTest::addColumn<int>("writes");
    QTest::addColumn<quint64>("expectedCount");

    QTest::newRow("0") << 0 << quint64(0);
    QTest::newRow("1") << 1 << quint64(1);
    QTest::newRow("5") << 5 << quint64(5);
}

void TestMemory::ioOutCount() {
    QFETCH(int, writes);
    QFETCH(quint64, expectedCount);

    MockIo io;
    io.resetCounters();

    for (int i = 0; i < writes; ++i) {
        io.out(uint16_t(i), uint8_t(i));
    }

    QCOMPARE(io.outCount(), expectedCount);
}

QTEST_MAIN(TestMemory)
