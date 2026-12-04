#include "GroundStation.hpp"
#include "BaseMeasurement.hpp"

#include <iostream>

bool GroundStation::Contains(std::string_view part) const
{
    return m_code.find(part) != std::string::npos;
}

void GroundStation::Receive(const BaseMeasurement& measurement) const
{
    std::cout << "Станция " << m_code << " приняла: " << measurement.Describe() << std::endl;
}
