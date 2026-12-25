#pragma once

#include <map>
#include <string>

// function template
template <typename T> T getMax(T a, T b) { return (a > b) ? a : b; }

// class template
template <typename K, typename V = double> class KeyValue {
  public:
    K key;
    V value;
    KeyValue(K k, V v) : key(k), value(v) {}
};

// Alias template
// Make template less generic and easier to use
// Note: the map will be sorted in descending order by key because of std::greater
template <typename T> using DescMap = std::map<std::string, T, std::greater<std::string>>;

// Define a variable template
template <typename T> constexpr T pi = T(3.1415926535897932385L);