#pragma once

#include "BaseMeasurement.hpp"
#include "IAlertable.hpp"

// Центр тревог. Работает с объектами только через контракт IAlertable
// и не знает, какие классы его реализуют.
class AlertCenter
{
private:
    int m_raised{ 0 };

public:
    // Через интерфейс: что за объект перед нами, не важно
    void Process(const IAlertable& source);

    // Проверка типа во время выполнения: тревогу можно поднять
    // только по тому, что реализует IAlertable.
    // Возвращает false, если объект этого контракта не выполняет.
    bool TryProcess(const BaseMeasurement& measurement);

    int GetRaisedCount() const
    {
        return m_raised;
    }
};
