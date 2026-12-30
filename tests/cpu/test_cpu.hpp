#pragma once

#include <QObject>

class TestCpu : public QObject {
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    // reset
    void reset_initialState();
    void reset_zeroesRegisters();

    // step
    void step_nop_returns4T();
    void step_halt_setsHalted();
    void step_illegalOpcode_setsStatus();

    // stepUntil
    void stepUntil_executesToTarget();
    void stepUntil_stopsAtTarget();

    // cycles
    void cycles_accumulates();

    // halted
    void halted_trueAfterHalt();

    // lastStatus
    void lastStatus_okAfterNop();
    void lastStatus_illegalOpcode();

    // Детерминизм
    void deterministic_sameResult();
};
