#pragma once
#include <cstddef>

#include "Array.h"

template <typename T>
class Stack {
  DynamicArray<T> array;

 public:
  Stack() = default;

  void push(const T& value) { array.push_back(value); }
  void pop() { array.pop_back(); }
  T& top() { return array.back(); }
  const T& top() const { return array.back(); }
  bool isEmpty() const { return array.isEmpty(); }
  size_t getSize() const { return array.getSize(); }

  T& operator[](size_t index) { return array[index]; }
  const T& operator[](size_t index) const { return array[index]; }

  void remove(size_t index) {
    if (index >= array.getSize()) {
      return;
    }
    for (size_t i = index; i + 1 < array.getSize(); ++i) {
      array[i] = array[i + 1];
    }
    array.pop_back();
  }
};