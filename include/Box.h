#pragma once

#include <iostream>
#include <memory>
#include <stdexcept>
#include <typeinfo>
using namespace std;

template <typename T> class Boxed;
// ---------- Box System ----------

/**
 * @brief Abstract base class for type-erased objects.
 *
 * The Box class defines a common interface for storing heterogeneous
 * values in a single container. It supports printing, type retrieval,
 * comparison, and safe casting via as<T>().
 */
class Box {
public:
  /// Virtual destructor to allow proper cleanup of derived objects.
  virtual ~Box() = default;

  /**
   * @brief Print the stored value to std::cout.
   */
  virtual void print() const = 0;

  /**
   * @brief Get the type information of the stored value.
   * @return const std::type_info& of the stored object.
   */
  virtual const std::type_info &type() const = 0;

  /**
   * @brief Compare the stored value with another Box for sorting.
   * @param other The Box to compare against.
   * @return true if this value is less than other's value.
   * @throws std::runtime_error if types do not match.
   */
  virtual bool less(const Box &other) const = 0;

  /**
   * @brief Safely cast the stored value to the requested type.
   *
   * @tparam T The type to cast to.
   * @return const T& Reference to the stored value.
   * @throws std::bad_cast if the stored type does not match T.
   */
  template <typename T> const T &as() const {
    if (typeid(T) != this->type()) {
      throw bad_cast();
    }
    return static_cast<const Boxed<T> *>(this)->getVal();
  }
};

/**
 * @brief Template class that stores a concrete value of type T.
 *
 * Boxed<T> implements the Box interface, allowing values of type T
 * to be stored in a heterogeneous container. It supports printing,
 * type retrieval, and comparisons for sorting.
 *
 * @tparam T The type of the stored value.
 */
template <typename T> class Boxed : public Box {
  T value; ///< The stored value.
public:
  /**
   * @brief Construct a new Boxed object.
   * @param v The value to store.
   */
  Boxed(const T &v) : value(v) {}

  /**
   * @brief Print the stored value to std::cout.
   */
  void print() const override { cout << value; }

  /**
   * @brief Get the type information of the stored value.
   * @return const std::type_info& representing T.
   */
  const std::type_info &type() const override { return typeid(T); }

  /**
   * @brief Compare with another Boxed object of the same type.
   * @param other The other Box to compare with.
   * @return true if this value < other.value.
   * @throws std::runtime_error if types do not match.
   */
  bool less(const Box &other) const override {
    if (type() != other.type())
      throw runtime_error("Type mismatch in comparison");
    return value < static_cast<const Boxed<T> &>(other).value;
  }

  /**
   * @brief Get the stored value.
   * @return const T& Reference to the stored value.
   */
  const T &getVal() const { return value; }
};
