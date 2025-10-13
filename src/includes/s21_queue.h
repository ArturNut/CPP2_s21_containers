#ifndef S21_QUEUE_H
#define S21_QUEUE_H

#include "s21_list.h"

template <typename T, typename Container = s21_list<T>>
class s21_queue {
 private:
  Container container_;

 public:
  // Конструкторы
  s21_queue() : container_(){};

  s21_queue(std::initializer_list<T> const& init) : container_(init) {}

  // Конструктор копирования
  s21_queue(const s21_queue& other) : container_(other.container_) {}

  // Конструктор перемещения
  s21_queue(s21_queue&& other) noexcept
      : container_(std::move(other.container_)) {}

  // Деструктор
  ~s21_queue() = default;

  // Операторы присваивания
  s21_queue& operator=(const s21_queue& other) {
    if (this != &other) {
      container_ = other.container_;
    }
    return *this;
  }

  s21_queue& operator=(s21_queue&& other) noexcept {
    if (this != &other) {
      container_ = std::move(other.container_);
    }
    return *this;
  }

  s21_queue& operator=(std::initializer_list<T> init) {
    container_ = init;
    return *this;
  }

  // Доступ к элементам
  T& front() { return container_.front(); }
  const T& front() const { return container_.front(); }

  T& back() { return container_.back(); }
  const T& back() const { return container_.back(); }

  // Вместимость
  bool empty() const noexcept { return container_.empty(); }
  size_t size() const noexcept { return container_.size(); }

  // Модификаторы
  void push(const T& value) { container_.push_back(value); }

  void push(T&& value) { container_.push_back(std::move(value)); }

  void pop() { container_.pop_front(); }

  void swap(s21_queue& other) noexcept { container_.swap(other.container_); }

  template <typename... Args>
  void insert_many_back(Args&&... args) {
    container_.insert_many_back(std::forward<Args>(args)...);
  }
};

#endif  // S21_QUEUE_H