#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <utility>
#include <type_traits>

// Forward declarations for nested containers
template <typename T, typename U> std::ostream& operator<<(std::ostream& os, const std::pair<T, U>& p);
template <typename... Ts> std::ostream& operator<<(std::ostream& os, const std::tuple<Ts...>& t);

// Print any iterable container (vector, set, map, deque, etc.) excluding std::string
template <typename T, typename = std::enable_if_t<!std::is_same_v<T, std::string>>, typename = decltype(std::declval<T>().begin())>
std::ostream& operator<<(std::ostream& os, const T& v) {
    os << "[";
    for (auto it = v.begin(); it != v.end(); ++it) {
        if (it != v.begin()) os << ", ";
        os << *it;
    }
    return os << "]";
}

template <typename T, typename U>
std::ostream& operator<<(std::ostream& os, const std::pair<T, U>& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}

template <typename... Ts>
std::ostream& operator<<(std::ostream& os, const std::tuple<Ts...>& t) {
    os << "(";
    std::apply([&os](const auto&... args) {
        size_t n = 0;
        ((os << (n++ ? ", " : "") << args), ...);
    }, t);
    return os << ")";
}

inline void debug_out() { std::cerr << std::endl; }

template <typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
    std::cerr << " " << H;
    if (sizeof...(T)) std::cerr << ",";
    debug_out(T...);
}

#define dbg(...) std::cerr << "[" << #__VA_ARGS__ << "]:", debug_out(__VA_ARGS__)
