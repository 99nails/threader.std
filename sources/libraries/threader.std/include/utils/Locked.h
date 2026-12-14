#pragma once

#include <mutex>

namespace Threader::Utils
{

template <typename T>
class Locked
{
public:
    Locked() = default;

    explicit Locked(T&& v)
        : _value(std::move(v))
    {}

    explicit Locked(const T& v)
        : _value(v)
    {}

    Locked& operator=(const Locked&) = delete;
    Locked(Locked&&) = delete;
    Locked& operator=(Locked&&) = delete;

    template <typename F>
    auto with(F&& f)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        return f(_value);
    }

    template <typename F>
    auto with(F&& f) const
    {
        std::lock_guard<std::mutex> lock(_mutex);
        return f(_value);
    }

    Locked& operator=(T v)
    {
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _value = std::move(v);
        }
        return *this;
    }

    operator T() const
    {
        std::lock_guard<std::mutex> lock(_mutex);
        return _value;
    }

private:
    mutable std::mutex _mutex;
    T _value;

};

}
