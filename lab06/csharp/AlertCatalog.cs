using System;
using System.Collections.Generic;

namespace Atmosphere;

/// <summary>
/// Каталог источников тревог. Ему всё равно, температура в нём или давление,
/// важно, чтобы по ним можно было подать тревогу, то есть тип реализует IAlertable.
/// </summary>
public class AlertCatalog<T> where T : IAlertable
{
    private readonly List<T> _items = new();

    public string Name { get; }

    public int Count => _items.Count;

    public AlertCatalog(string name)
    {
        Name = name;
    }

    // Индексатор вместо operator[]; возвращает T, а не IAlertable
    public T this[int index] => _items[index];

    // Обычные методы: всё, что им нужно, задано параметром класса T
    public void Add(T item)
    {
        ArgumentNullException.ThrowIfNull(item);
        _items.Add(item);
    }

    public int CountAlerts()
    {
        int count = 0;
        foreach (T item in _items)
        {
            if (item.NeedsAlert)
            {
                count++;
            }
        }
        return count;
    }

    public List<T> ReleaseAll()
    {
        var released = new List<T>(_items);
        _items.Clear();
        return released;
    }

    // Обобщённый метод: свой параметр U, помимо T
    public void TakeAll<U>(AlertCatalog<U> other) where U : T
    {
        foreach (U item in other.ReleaseAll())
        {
            _items.Add(item);
        }
    }

    // Ещё один обобщённый метод: параметр TResult
    public List<TResult> Select<TResult>(Func<T, TResult> selector)
    {
        var result = new List<TResult>();
        foreach (T item in _items)
        {
            result.Add(selector(item));
        }
        return result;
    }

    public void ForEach(Action<T> action)
    {
        foreach (T item in _items)
        {
            action(item);
        }
    }
}
