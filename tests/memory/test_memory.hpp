#pragma once

#include <QObject>

class TestMemory : public QObject {
    Q_OBJECT

private slots:
    // Data-Driven Testing: имяТеста_data() + имяТеста()
    void readWrite_data();
    void readWrite();

    void readCount_data();
    void readCount();

    void writeCount_data();
    void writeCount();

    void lastAddr_data();
    void lastAddr();

    void resetCounters_data();
    void resetCounters();

    void boundary_data();
    void boundary();

    void fill_data();
    void fill();

    // IoBus
    void ioInOut_data();
    void ioInOut();

    void ioInCount_data();
    void ioInCount();

    void ioOutCount_data();
    void ioOutCount();
};
