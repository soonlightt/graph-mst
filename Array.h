#pragma once
#include <stdexcept>

template <typename T>
class DynamicArray {
 private:
  T* data;
  size_t size;
  size_t capacity;

  void reallocate(size_t newCapacity) {
    T* newData = new T[newCapacity];
    for (size_t i = 0; i < size; ++i) {
      newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
  }

 public:
  DynamicArray() : data(nullptr), size(0), capacity(0) {}

  explicit DynamicArray(size_t initialSize)
      : data(initialSize > 0 ? new T[initialSize] : nullptr),
        size(initialSize),
        capacity(initialSize) {}

  DynamicArray(const DynamicArray& other)
      : data(nullptr), size(other.size), capacity(other.capacity) {
    if (capacity > 0) {
      data = new T[capacity];
      for (size_t i = 0; i < size; ++i) {
        data[i] = other.data[i];
      }
    }
  }

  DynamicArray& operator=(const DynamicArray& other) {
    if (this != &other) {
      delete[] data;
      size = other.size;
      capacity = other.capacity;
      data = (capacity > 0) ? new T[capacity] : nullptr;
      for (size_t i = 0; i < size; ++i) {
        data[i] = other.data[i];
      }
    }
    return *this;
  }

  ~DynamicArray() { delete[] data; }

  size_t getSize() const { return size; }

  size_t getCapacity() const { return capacity; }

  T& operator[](size_t index) {
    if (index >= size) throw std::out_of_range("Index out of range");
    return data[index];
  }

  const T& operator[](size_t index) const {
    if (index >= size) throw std::out_of_range("Index out of range");
    return data[index];
  }

  void push_back(const T& value) {
    if (size == capacity) {
      size_t newCapacity = (capacity == 0) ? 1 : capacity * 2;
      reallocate(newCapacity);
    }
    data[size] = value;
    size++;
  }

  void pop_back() {
    if (size > 0) {
      size--;
    }
  }

  void clear() { size = 0; }

  T* getData() { return data; }
  const T* getData() const { return data; }

  T& back() {
    if (size == 0) {
      throw std::runtime_error("Array is empty");
    }
    return data[size - 1];
  }

  const T& back() const {
    if (size == 0) {
      throw std::runtime_error("Array is empty");
    }
    return data[size - 1];
  }

  bool isEmpty() const { return size == 0; }
};