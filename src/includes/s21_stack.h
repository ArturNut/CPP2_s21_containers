#ifndef S21_STACK_H
#define S21_STACK_H

#include "s21_vector.h"

template <typename T>
class s21_stack {
 private:
  s21_vector<T> container_;

 public:
  // Конструкторы
  s21_stack() : container_(){};

  s21_stack(std::initializer_list<T> const& init) : container_(init) {}

  // Конструктор копирования
  s21_stack(const s21_stack& other) : container_(other.container_) {}

  // Конструктор перемещения
  s21_stack(s21_stack&& other) noexcept
      : container_(std::move(other.container_)) {}

  // Деструктор
  ~s21_stack() = default;

  // Операторы присваивания
  s21_stack& operator=(const s21_stack& other) {
    if (this != &other) {
      container_ = other.container_;
    }
    return *this;
  }

  s21_stack& operator=(s21_stack&& other) noexcept {
    if (this != &other) {
      container_ = std::move(other.container_);
    }
    return *this;
  }

  s21_stack& operator=(std::initializer_list<T> init) {
    container_ = init;
    return *this;
  }

  // Доступ к элементам
  T& top() { return container_.back(); }
  const T& top() const { return container_.back(); }

  // Вместимость
  bool empty() const noexcept { return container_.empty(); }
  size_t size() const noexcept { return container_.size(); }

  // Модификаторы
  void push(const T& value) { container_.push_back(value); }

  void push(T&& value) { container_.push_back(std::move(value)); }

  void pop() { container_.pop_back(); }

  void swap(s21_stack& other) noexcept { container_.swap(other.container_); }

  template <typename... Args>
  void insert_many_back(Args&&... args) {
    container_.insert_many_back(std::forward<Args>(args)...);
  }
};

#endif  // S21_STACK_H