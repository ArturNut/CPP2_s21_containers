#ifndef S21_ARRAY_H
#define S21_ARRAY_H

#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

namespace s21 {
template <typename T, size_t N>
class s21_array {
 private:
  T data_[N];

 public:
  // Итераторы
  class iterator {
   private:
    T* ptr_;

   public:
    // Псевдонимы типов информация для внешнего кода
    using value_type = T;
    using reference = T&;
    using pointer = T*;
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;

    explicit iterator(T* ptr = nullptr) : ptr_(ptr) {}

    // Операторы итератора
    reference operator*() const { return *ptr_; }
    pointer operator->() const { return ptr_; }

    // ПРЕФИКСНЫЙ (++it) - возвращает новое значение
    iterator& operator++() {
      ++ptr_;
      return *this;
    }

    // ПОСТФИКСНЫЙ (it++) - возвращает старое значение
    iterator operator++(int) {
      iterator temp = *this;
      ++ptr_;
      return temp;
    }

    iterator& operator--() {
      --ptr_;
      return *this;
    }

    iterator operator--(int) {
      iterator temp = *this;
      --ptr_;
      return temp;
    }

    iterator& operator+=(difference_type n) {
      ptr_ += n;
      return *this;
    }

    iterator& operator-=(difference_type n) {
      ptr_ -= n;
      return *this;
    }

    iterator operator+(difference_type n) const { return iterator(ptr_ + n); }

    iterator operator-(difference_type n) const { return iterator(ptr_ - n); }

    difference_type operator-(const iterator& other) const {
      return ptr_ - other.ptr_;
    }

    reference operator[](difference_type n) const { return ptr_[n]; }

    bool operator==(const iterator& other) const { return ptr_ == other.ptr_; }
    bool operator!=(const iterator& other) const { return ptr_ != other.ptr_; }
    bool operator<(const iterator& other) const { return ptr_ < other.ptr_; }
    bool operator>(const iterator& other) const { return ptr_ > other.ptr_; }
    bool operator<=(const iterator& other) const { return ptr_ <= other.ptr_; }
    bool operator>=(const iterator& other) const { return ptr_ >= other.ptr_; }

    friend iterator operator+(difference_type n, const iterator& it) {
      return iterator(it.ptr_ + n);
    }
  };

  class const_iterator {
   private:
    const T* ptr_;

   public:
    using value_type = const T;
    using reference = const T&;
    using pointer = const T*;
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;

    explicit const_iterator(const T* ptr = nullptr) : ptr_(ptr) {}
    const_iterator(const iterator& it) : ptr_(it.operator->()) {}

    // Операторы const_iterator
    reference operator*() const { return *ptr_; }
    pointer operator->() const { return ptr_; }

    const_iterator& operator++() {
      ++ptr_;
      return *this;
    }

    const_iterator operator++(int) {
      const_iterator temp = *this;
      ++ptr_;
      return temp;
    }

    const_iterator& operator--() {
      --ptr_;
      return *this;
    }

    const_iterator operator--(int) {
      const_iterator temp = *this;
      --ptr_;
      return temp;
    }

    const_iterator& operator+=(difference_type n) {
      ptr_ += n;
      return *this;
    }

    const_iterator& operator-=(difference_type n) {
      ptr_ -= n;
      return *this;
    }

    const_iterator operator+(difference_type n) const {
      return const_iterator(ptr_ + n);
    }

    const_iterator operator-(difference_type n) const {
      return const_iterator(ptr_ - n);
    }

    difference_type operator-(const const_iterator& other) const {
      return ptr_ - other.ptr_;
    }

    reference operator[](difference_type n) const { return ptr_[n]; }

    bool operator==(const const_iterator& other) const {
      return ptr_ == other.ptr_;
    }
    bool operator!=(const const_iterator& other) const {
      return ptr_ != other.ptr_;
    }
    bool operator<(const const_iterator& other) const {
      return ptr_ < other.ptr_;
    }
    bool operator>(const const_iterator& other) const {
      return ptr_ > other.ptr_;
    }
    bool operator<=(const const_iterator& other) const {
      return ptr_ <= other.ptr_;
    }
    bool operator>=(const const_iterator& other) const {
      return ptr_ >= other.ptr_;
    }

    friend const_iterator operator+(difference_type n,
                                    const const_iterator& it) {
      return const_iterator(it.ptr_ + n);
    }
  };

  // Конструкторы
  s21_array() : data_{} {}

  s21_array(std::initializer_list<T> init) {
    if (init.size() > N) {
      throw std::out_of_range("Too many elements in initializer list");
    }

    size_t i = 0;
    for (const auto& item : init) {
      data_[i++] = item;
    }

    for (; i < N;) {
      data_[i++] = T();
    }
  }

  // Конструктор копирования
  s21_array(const s21_array& other) = default;

  // Конструктор перемещения
  s21_array(s21_array&& other) noexcept = default;

  // Деструктор
  ~s21_array() = default;

  // Операторы присваивания
  s21_array& operator=(const s21_array& other) = default;

  // s21_array& operator=(s21_array&& other) = default;

  s21_array& operator=(s21_array&& other) noexcept {
    for (size_t i = 0; i < N; ++i) {
      data_[i] = std::move(other.data_[i]);  // Перемещение каждого элемента
    }
    return *this;
  }

  s21_array& operator=(std::initializer_list<T> init) {
    s21_array temp(init);
    swap(temp);
    return *this;
  }

  // Доступ к элементам
  T& at(size_t pos) {
    if (pos > N) {
      throw std::out_of_range("s21_array::at");
    }
    return data_[pos];
  }

  const T& at(size_t pos) const {
    if (pos > N) {
      throw std::out_of_range("s21_array::at");
    }
    return data_[pos];
  }

  T& operator[](size_t pos) { return data_[pos]; }
  const T& operator[](size_t pos) const { return data_[pos]; }

  T& front() { return data_[0]; }
  const T& front() const { return data_[0]; }

  T& back() { return data_[N - 1]; }
  const T& back() const { return data_[N - 1]; }

  T* data() noexcept { return data_; }
  const T* data() const noexcept { return data_; }

  // // Доступ к итераторам
  iterator begin() noexcept { return iterator(data_); }
  iterator end() noexcept { return iterator(data_ + N); }
  const_iterator begin() const noexcept { return const_iterator(data_); }
  const_iterator end() const noexcept { return const_iterator(data_ + N); }

  // Вместимость
  bool empty() const noexcept { return N == 0; }
  size_t size() const noexcept { return N; }

  size_t max_size() const noexcept {
    // Максимальное количество элементов
    size_t max_elements = std::numeric_limits<size_t>::max() / sizeof(T);

    // Ограничение для совместимости с разностью указателей
    return std::min(max_elements,
                    static_cast<size_t>(std::numeric_limits<ptrdiff_t>::max()));
  }

  // Начиная с C++11, std::swap имеет специализацию для массивов
  // Эта специализация делает поэлементный swap массивов
  // Т.е. меняются значения массивов указатели на значения остаются теме же

  void swap(s21_array& other) noexcept { std::swap(data_, other.data_); }

  // Поэтому поэлементный std::swap возможен как варинат реализации

  // void swap(s21_array& other) noexcept {
  //     for (size_t i = 0; i < N; ++i) {
  //         std::swap(data_[i], other.data_[i]);
  //     }
  // }
};
}  // namespace s21

#endif  // S21_ARRAY_H