#pragma once

// Собирает несколько лямбд в один объект: operator() каждой лямбды становится перегрузкой.
// Нужен для std::visit.
template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};
