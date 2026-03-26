#pragma once

#include "Box.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

/**
 * @brief A Python-like heterogeneous list implemented in C++.
 *
 * PyList stores heterogeneous elements using type-erasure (Box/Boxed).
 * It supports common Python list operations, as well as stack and queue
 * methods.
 */
class PyList {
  std::vector<std::shared_ptr<Box>> data; ///< Underlying container
public:
  // ---------- Core List Operations ----------

  /**
   * @brief Append a value to the end of the list.
   * @tparam T Type of value.
   * @param val The value to append.
   */
  template <typename T> void append(const T &val) {
    data.push_back(std::make_shared<Boxed<T>>(val));
  }

  /**
   * @brief Count occurrences of a value in the list.
   * @tparam T Type of value.
   * @param val The value to count.
   * @return Number of occurrences.
   */
  template <typename T> int count(const T &val) const {
    int counter = 0;
    for (auto &item : data) {
      if (item->type() == typeid(T) && item->as<T>() == val) {
        counter++;
      }
    }
    return counter;
  }

  /**
   * @brief Extend this list by appending elements from another PyList.
   * @param other The other PyList.
   */
  void extend(const PyList &other) {
    data.insert(data.end(), other.data.begin(), other.data.end());
  }

  /**
   * @brief Return first index of a value.
   * @tparam T Type of value.
   * @param val The value to search.
   * @return Index of first occurrence.
   * @throws std::runtime_error if not found.
   */
  template <typename T> int index(const T &val) const {
    for (size_t i = 0; i < data.size(); i++) {
      if (data[i]->type() == typeid(T) && data[i]->as<T>() == val) {
        return (int)i;
      }
    }
    throw std::runtime_error("Value not found");
  }

  /**
   * @brief Insert a value at a given position.
   * @tparam T Type of value.
   * @param i Index position.
   * @param val Value to insert.
   */
  template <typename T> void insert(size_t i, const T &val) {
    if (i > data.size())
      throw std::out_of_range("Index out of range");
    data.insert(data.begin() + i, std::make_shared<Boxed<T>>(val));
  }

  /**
   * @brief Remove and return element at index.
   * @param i Index (default last element).
   * @return Shared pointer to removed element.
   */
  std::shared_ptr<Box> pop(size_t i = (size_t)-1) {
    if (data.empty())
      throw std::out_of_range("Pop from empty list");
    if (i == (size_t)-1)
      i = data.size() - 1;
    if (i >= data.size())
      throw std::out_of_range("Index out of range");
    auto val = data[i];
    data.erase(data.begin() + i);
    return val;
  }

  /**
   * @brief Remove first occurrence of a value.
   * @tparam T Type of value.
   * @param val The value to remove.
   * @throws std::runtime_error if value not found.
   */
  template <typename T> void remove(const T &val) {
    for (auto it = data.begin(); it != data.end(); ++it) {
      if ((*it)->type() == typeid(T) && (*it)->as<T>() == val) {
        data.erase(it);
        return;
      }
    }
    throw std::runtime_error("Value not found");
  }

  /**
   * @brief Reverse the list in place.
   */
  void reverse() { std::reverse(data.begin(), data.end()); }

  /**
   * @brief Sort the list. Groups by type.
   * @param rev Reverse order if true.
   */
  void sort(bool rev = false) {
    auto cmp = [rev](const std::shared_ptr<Box> &a,
                     const std::shared_ptr<Box> &b) {
      if (a->type() == b->type()) {
        return rev ? b->less(*a) : a->less(*b);
      }
      return a->type().before(b->type());
    };
    std::sort(data.begin(), data.end(), cmp);
  }

  /**
   * @brief Clear the list.
   */
  void clear() { data.clear(); }

  /**
   * @brief Return a shallow copy of the list.
   * @return PyList copy.
   */
  PyList copy() const {
    PyList newList;
    newList.data = data;
    return newList;
  }

  /**
   * @brief Concatenate two lists.
   * @param other Another PyList.
   * @return New concatenated list.
   */
  PyList operator+(const PyList &other) const {
    PyList result = *this;
    result.extend(other);
    return result;
  }

  /**
   * @brief Check if a value exists in the list.
   * @tparam T Type of value.
   * @param val Value to check.
   * @return true if exists.
   */
  template <typename T> bool contains(const T &val) const {
    for (auto &item : data) {
      if (item->type() == typeid(T) && item->as<T>() == val) {
        return true;
      }
    }
    return false;
  }

  /**
   * @brief Access element by index.
   * @param i Index.
   * @return Shared pointer to element.
   */
  std::shared_ptr<Box> operator[](size_t i) const {
    if (i >= data.size())
      throw std::out_of_range("Index out of range");
    return data[i];
  }

  /**
   * @brief Get length of list.
   * @return Size of list.
   */
  size_t len() const { return data.size(); }

  /**
   * @brief Replace element at index with new value.
   * @tparam T Type of value.
   * @param i Index.
   * @param val Value.
   */
  template <typename T> void setitem(size_t i, const T &val) {
    if (i >= data.size())
      throw std::out_of_range("Index out of range");
    data[i] = std::make_shared<Boxed<T>>(val);
  }

  /**
   * @brief Iterator begin().
   */
  auto begin() { return data.begin(); }

  /**
   * @brief Iterator end().
   */
  auto end() { return data.end(); }

  /**
   * @brief Slice from start to end (exclusive).
   * @param start Start index.
   * @param end End index.
   * @return New PyList.
   */
  PyList slice(int start, int end) const {
    if (start < 0)
      start += (int)data.size();
    if (end < 0)
      end += (int)data.size();
    if (start < 0)
      start = 0;
    if (end > (int)data.size())
      end = (int)data.size();

    PyList sub;
    for (int i = start; i < end; i++) {
      sub.data.push_back(data[i]);
    }
    return sub;
  }

  // ---------- Stack Methods ----------

  template <typename T> void push(const T &val) { append(val); }

  std::shared_ptr<Box> pop_stack() { return pop(); }

  // ---------- Queue Methods ----------

  void enqueue(const std::shared_ptr<Box> &val) { data.push_back(val); }

  std::shared_ptr<Box> dequeue() {
    if (data.empty())
      throw std::out_of_range("Dequeue from empty list");
    auto val = data.front();
    data.erase(data.begin());
    return val;
  }

  // ---------- Utility ----------

  /**
   * @brief Print list in Python-like format.
   */
  void print() const {
    std::cout << "[";
    for (size_t i = 0; i < data.size(); i++) {
      data[i]->print();
      if (i + 1 < data.size())
        std::cout << ", ";
    }
    std::cout << "]";
  }
};

/**
 * @brief Stream operator for PyList.
 * @param os Output stream.
 * @param p PyList.
 * @return Reference to os.
 */
std::ostream &operator<<(std::ostream &os, const PyList &p) {
  os << "[";
  for (size_t i = 0; i < p.len(); i++) {
    p[i]->print();
    if (i + 1 < p.len())
      os << ", ";
  }
  os << "]";
  return os;
}
