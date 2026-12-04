#include "AlertCenter.hpp"

#include <iostream>

void AlertCenter::Process(const IAlertable& source)
{
    if (source.NeedsAlert())
    {
        ++m_raised;
        std::cout << "ТРЕВОГА: " << source.GetAlertText() << std::endl;
    }
    else
    {
        std::cout << "Тревога не нужна" << std::endl;
    }
}

bool AlertCenter::TryProcess(const BaseMeasurement& measurement)
{
    if (const IAlertable* alertable = dynamic_cast<const IAlertable*>(&measurement))
    {
        Process(*alertable);
        return true;
    }
    std::cout << "#" << measurement.GetNumber() << ": тревоги по этому измерению не подаются" << std::endl;
    return false;
}
