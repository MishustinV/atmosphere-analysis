#include "FundSearch.hpp"

std::shared_ptr<BaseMeasurement> Find(const Storage& storage, int number)
{
    for (const std::shared_ptr<BaseMeasurement>& item : storage)
    {
        if (item->GetNumber() == number)
        {
            return item;
        }
    }
    return nullptr;
}

std::shared_ptr<BaseMeasurement> Find(const Storage& storage, std::string_view parameter)
{
    for (const std::shared_ptr<BaseMeasurement>& item : storage)
    {
        if (item->GetParameter() == parameter)
        {
            return item;
        }
    }
    return nullptr;
}
