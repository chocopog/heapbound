// Helpers for harness.cpp files. Every argument of your function is one line of input.
//   vector<int>          "4 8 15"      (an empty line is an empty vector)
//   vector<vector<int>>  number of rows on one line, then one line per row
#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T> struct is_vector : std::false_type {};
template <typename T> struct is_vector<std::vector<T>> : std::true_type {};

template <typename T> T read() {
    std::string line;
    std::getline(std::cin, line);
    if constexpr (std::is_same_v<T, std::string>) {
        return line;
    } else if constexpr (std::is_same_v<T, bool>) {
        return line == "true";
    } else if constexpr (is_vector<T>::value) {
        using Item = typename T::value_type;
        T result;
        if constexpr (is_vector<Item>::value) {
            int rows = std::stoi(line);
            for (int i = 0; i < rows; i++) result.push_back(read<Item>());
        } else {
            std::istringstream in(line);
            Item item;
            while (in >> item) result.push_back(item);
        }
        return result;
    } else {
        std::istringstream in(line);
        T value{};
        in >> value;
        return value;
    }
}

template <typename T> void print(const T& value) {
    if constexpr (std::is_same_v<T, bool>) {
        std::cout << (value ? "true" : "false") << "\n";
    } else if constexpr (is_vector<T>::value) {
        if constexpr (is_vector<typename T::value_type>::value) {
            for (const auto& row : value) print(row);
        } else {
            for (std::size_t i = 0; i < value.size(); i++) std::cout << (i ? " " : "") << value[i];
            std::cout << "\n";
        }
    } else {
        std::cout << value << "\n";
    }
}

template <typename A, typename B> void print(const std::pair<A, B>& value) {
    std::cout << value.first << " " << value.second << "\n";
}
