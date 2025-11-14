#pragma once

#include <string>


struct RomanMapping {
    int value;
    const char* numeral;
};


inline const RomanMapping roman_data[] = {
    {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
    {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
    {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
};

inline std::string int_to_roman(int num) {
    std::string result = "";
    for (const auto& entry : roman_data) {
        while (num >= entry.value) {
            result += entry.numeral;
            num -= entry.value;
        }
    }
    return result;
}