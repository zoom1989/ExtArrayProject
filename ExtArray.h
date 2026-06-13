#ifndef EXTARRAY_H
#define EXTARRAY_H

#include <utility>
#include <initializer_list>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <typeinfo>

template <typename T>
class ExtArray
{
private:
    std::vector<T> extended_array;
    size_t _size;

public:
    ExtArray(std::initializer_list<T> l) : extended_array(l)
    {
        _size = l.size();
    }

    ExtArray(int size) : _size(size)
    {
        extended_array.resize(_size);
    }

    T& operator[](size_t index)
    {
        return extended_array[index];
    }

    size_t size()
    {
        return _size;
    }

    double mean()
    {
        if (_size == 0) return 0.0;

        double sum = 0;
        for (size_t i = 0; i < _size; i++)
        {
            sum += extended_array[i];
        }
        return sum / _size;
    }

    double mean(size_t start, size_t end)
    {
        if (start >= end || end > _size)
        {
            throw std::invalid_argument("Invalid range: start >= end or end > size");
        }

        double sum = 0;
        for (size_t i = start; i < end; i++)
        {
            sum += extended_array[i];
        }
        return sum / (end - start);
    }

    double median()
    {
        if (_size == 0) return 0.0;

        std::vector<T> temp_array;
        std::copy(extended_array.begin(), extended_array.end(), std::back_inserter(temp_array));
        std::sort(temp_array.begin(), temp_array.end());

        if (_size % 2 == 1)
        {
            return temp_array[_size / 2];
        }
        else
        {
            return static_cast<double>(temp_array[(_size / 2) - 1] + temp_array[_size / 2]) / 2.0;
        }
    }

    std::pair<T, int> mode()
    {
        if (_size == 0) return std::pair<T, int>(T(), 0);

        T max_val = extended_array[0];
        int max_count = 0;

        for (size_t i = 0; i < _size; i++)
        {
            int count = 0;
            for (size_t j = 0; j < _size; j++)
            {
                if (extended_array[j] == extended_array[i])
                {
                    count++;
                }
            }
            if (count > max_count)
            {
                max_count = count;
                max_val = extended_array[i];
            }
        }
        return std::pair<T, int>(max_val, max_count);
    }

    // Общая версия для неподдерживаемых типов (выбрасывает исключение)
    int checkSum()
    {
        throw std::bad_typeid();
    }
};

// Специализация для int
template <>
inline int ExtArray<int>::checkSum()
{
    if (_size == 0) return 0;

    int count = 0;
    for (size_t i = 0; i < _size; i++)
    {
        int val = extended_array[i];
        if (val != 0 && val != 1)
        {
            throw std::logic_error("Array contains values other than 0 and 1");
        }
        if (val == 1)
        {
            count++;
        }
    }
    return count;
}

// Специализация для bool
template <>
inline int ExtArray<bool>::checkSum()
{
    if (_size == 0) return 0;

    int count = 0;
    for (size_t i = 0; i < _size; i++)
    {
        int val = extended_array[i] ? 1 : 0;
        if (val == 1)
        {
            count++;
        }
    }
    return count;
}

#endif