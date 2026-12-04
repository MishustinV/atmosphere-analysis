#pragma once

#include "IAlertable.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Каталог источников тревог. Ему всё равно, температура в нём или давление,
// важно, чтобы по ним можно было подать тревогу, то есть тип реализует IAlertable.
template <typename T>
requires std::derived_from<T, IAlertable>
class AlertCatalog
{
private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_items{};

public:
    explicit AlertCatalog(std::string_view name)
        : m_name{ name }
    {
    }

    // Обычные методы: всё, что им нужно, задано параметром класса T
    void Add(std::unique_ptr<T> item)
    {
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] const std::string& GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    // Возвращает T&, а не IAlertable&: доступны все методы точного типа
    T& operator[](std::size_t index)
    {
        return *m_items.at(index); // at проверяет границы
    }

    [[nodiscard]] std::size_t CountAlerts() const
    {
        std::size_t count = 0;
        for (const std::unique_ptr<T>& item : m_items)
        {
            if (item->NeedsAlert()) // метод интерфейса IAlertable
            {
                ++count;
            }
        }
        return count;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {}); // отдать всё, остаться пустым
    }

    // Шаблонный метод: свой параметр U, помимо T
    template <typename U>
    requires std::derived_from<U, T>
    void TakeAll(AlertCatalog<U>& other)
    {
        for (std::unique_ptr<U>& item : other.ReleaseAll())
        {
            m_items.push_back(std::move(item));
        }
    }

    // Ещё один шаблонный метод: параметр Visitor - любой вызываемый объект
    template <typename Visitor>
    requires std::invocable<Visitor&, T&>
    void ForEach(Visitor&& visitor)
    {
        for (std::unique_ptr<T>& item : m_items)
        {
            visitor(*item);
        }
    }
};
