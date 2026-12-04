#pragma once

#include <string>

// Интерфейс: контракт «по этому измерению подаётся тревога».
// Только чисто виртуальные методы и виртуальный деструктор, полей нет.
// По регламенту (условно) тревоги подают по температуре и давлению,
// влажность только записывается, поэтому в BaseMeasurement этому контракту не место.
class IAlertable
{
public:
    virtual ~IAlertable() noexcept = default;

    virtual bool NeedsAlert() const = 0;
    virtual std::string GetAlertText() const = 0;
};
