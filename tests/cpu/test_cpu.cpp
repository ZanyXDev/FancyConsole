#include "test_cpu.hpp"

#include "cpu.hpp"
#include "mock_memory.hpp"
#include "mock_io.hpp"

#include <QTest>

using namespace console;
using namespace console::test;

void TestCpu::init() {}
void TestCpu::cleanup() {}

void TestCpu::reset_initialState() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);

    cpu.reset();

    QCOMPARE(cpu.regs().a, 0);
    QCOMPARE(cpu.regs().f, 0);
    QCOMPARE(cpu.regs().pc, 0);
    QCOMPARE(cpu.cycles(), 0u);
    QCOMPARE(cpu.halted(), false);
    QCOMPARE(cpu.lastStatus(), CpuStatus::Ok);
}

void TestCpu::reset_zeroesRegisters() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);

    cpu.regs().a = 0x42;
    cpu.regs().pc = 0x1234;
    cpu.setCycles(1000);

    cpu.reset();

    QCOMPARE(cpu.regs().a, 0);
    QCOMPARE(cpu.regs().pc, 0);
    QCOMPARE(cpu.cycles(), 0u);
}

void TestCpu::step_nop_returns4T() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    mem.data()[0x0000] = 0x00; // NOP

    const Cycles t = cpu.step();

    QCOMPARE(t, 4u);
    QCOMPARE(cpu.cycles(), 4u);
    QCOMPARE(cpu.regs().pc, 1);
}

void TestCpu::step_halt_setsHalted() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    mem.data()[0x0000] = 0x76; // HALT
    cpu.step();

    QCOMPARE(cpu.halted(), true);
}

void TestCpu::step_illegalOpcode_setsStatus() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    mem.data()[0x0000] = 0xFF;
    cpu.step();

    QCOMPARE(cpu.lastStatus(), CpuStatus::IllegalOpcode);
}

void TestCpu::stepUntil_executesToTarget() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    for (int i = 0; i < 10; ++i) {
        mem.data()[i] = 0x00;
    }

    const Cycles executed = cpu.stepUntil(40);

    QCOMPARE(executed, 40u);
    QCOMPARE(cpu.cycles(), 40u);
    QCOMPARE(cpu.regs().pc, 10);
}

void TestCpu::stepUntil_stopsAtTarget() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    mem.data()[0x0000] = 0x00; // NOP
    mem.data()[0x0001] = 0x76; // HALT

    const Cycles executed = cpu.stepUntil(100);

    QCOMPARE(executed, 4u);
    QCOMPARE(cpu.cycles(), 4u);
    QCOMPARE(cpu.halted(), false);
}

void TestCpu::cycles_accumulates() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    mem.data()[0x0000] = 0x00;
    mem.data()[0x0001] = 0x00;

    cpu.step();
    QCOMPARE(cpu.cycles(), 4u);

    cpu.step();
    QCOMPARE(cpu.cycles(), 8u);
}

void TestCpu::halted_trueAfterHalt() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    QCOMPARE(cpu.halted(), false);
    mem.data()[0x0000] = 0x76;
    cpu.step();
    QCOMPARE(cpu.halted(), true);
}

void TestCpu::lastStatus_okAfterNop() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    mem.data()[0x0000] = 0x00;
    cpu.step();

    QCOMPARE(cpu.lastStatus(), CpuStatus::Ok);
}

void TestCpu::lastStatus_illegalOpcode() {
    MockMemory mem;
    MockIo io;
    CPU cpu(mem, io);
    cpu.reset();

    mem.data()[0x0000] = 0xFF;
    cpu.step();

    QCOMPARE(cpu.lastStatus(), CpuStatus::IllegalOpcode);
}

void TestCpu::deterministic_sameResult() {
    auto run = []() {
        MockMemory mem;
        MockIo io;
        CPU cpu(mem, io);
        cpu.reset();

        for (int i = 0; i < 10; ++i) {
            mem.data()[i] = 0x00;
        }
        cpu.stepUntil(40);

        return std::make_tuple(cpu.regs().a, cpu.regs().pc, cpu.cycles());
    };

    auto r1 = run();
    auto r2 = run();

    QCOMPARE(std::get<0>(r1), std::get<0>(r2));
    QCOMPARE(std::get<1>(r1), std::get<1>(r2));
    QCOMPARE(std::get<2>(r1), std::get<2>(r2));
}

QTEST_MAIN(TestCpu)
