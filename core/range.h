#pragma once

#include <algorithm>
#include <concepts>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
struct Range{
    T start;
    T end;

    template<Numeric T2>
    bool is_in_range(T2 p_value){
        return start <= p_value && p_value <= end; 
    }
    template<Numeric T2>
    double clamp(T2 p_value){
        return std::clamp((T)p_value, start, end);
    }
};