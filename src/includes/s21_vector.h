#ifndef S21_VECTOR_H
#define S21_VECTOR_H

#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

namespace s21 {

template <typename T>
class s21_vector {
 private:
  T* data_ = nullptr;
  size_t size_ = 0;
  size_t capacity_ = 0;

  // Для изменения capacity
  void reallocate(size_t new_capacity) {
    // Доп. условие for better error protection
    if (new_capacity < size_) {
      new_capacity = size_;
    }

    T* new_data = nullptr;
    if (new_capacity > 0) {
      new_data = static_cast<T*>(::operator new(new_capacity * sizeof(T)));

      // Переносим существующие элементы
      for (size_t i = 0; i < size_; ++i) {
        try {
          new (&new_data[i]) T(std::move(data_[i]));
          data_[i].~T();
        } catch (...) {
          // В случае исключения уничтожаем созданные объекты
          for (size_t j = 0; j < i; ++j) {
            new_data[j].~T();
          }
          ::operator delete(new_data);
          throw;
        }
      }
    }

    // Освобождаем старую память
    ::operator delete(data_);
    data_ = new_data;
    capacity_ = new_capacity;
  }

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
  s21_vector() = default;

  explicit s21_vector(size_t count, const T& value = T()) {
    if (count > 0) {
      // выделение памяти без вызова конструктора
      data_ = static_cast<T*>(::operator new(count * sizeof(T)));
      capacity_ = count;

      try {
        for (; size_ < count; ++size_) {
          //  вызов конструктора в уже выделенной памяти
          // создается копия value в каждой ячейке массива
          new (&data_[size_]) T(value);
        }
      } catch (...) {
        clear();
        throw;
      }
    }
  }

  /**
  Конструктор диапазона
  Если записать template<typename InputIt>
  компилятор ошибочно выбирает этот конструктор,
  например при s21_vector<int> v(7, 8);.
  InputIt - любой тип итератора (input iterator или лучше).
  Работает с любыми контейнерами и диапазонами
  **/
  template <std::input_iterator InputIt>  //-std=c++20
  s21_vector(InputIt first, InputIt last) {
    s21_vector temp;
    for (; first != last; ++first) {
      temp.push_back(*first);
    }
    swap(temp);
  }

  s21_vector(std::initializer_list<T> init)
      : s21_vector(init.begin(), init.end()) {}

  // Конструктор копирования
  s21_vector(const s21_vector& other)
      : s21_vector(other.begin(), other.end()) {}

  // Конструктор перемещения
  s21_vector(s21_vector&& other) noexcept
      : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  // Деструктор
  ~s21_vector() {
    clear();
    ::operator delete(data_);
  }

  // Операторы присваивания
  s21_vector& operator=(const s21_vector& other) {
    if (this != &other) {
      s21_vector temp(other);
      swap(temp);
    }
    return *this;
  }

  s21_vector& operator=(s21_vector&& other) noexcept {
    if (this != &other) {
      clear();
      ::operator delete(data_);

      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;

      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  s21_vector& operator=(std::initializer_list<T> init) {
    s21_vector temp(init);
    swap(temp);
    return *this;
  }

  // Доступ к элементам
  T& at(size_t pos) {
    if (pos >= size_) {
      throw std::out_of_range("s21_vector::at");
    }
    return data_[pos];
  }

  const T& at(size_t pos) const {
    if (pos >= size_) {
      throw std::out_of_range("s21_vector::at");
    }
    return data_[pos];
  }

  T& operator[](size_t pos) { return data_[pos]; }
  const T& operator[](size_t pos) const { return data_[pos]; }

  T& front() { return data_[0]; }
  const T& front() const { return data_[0]; }

  T& back() { return data_[size_ - 1]; }
  const T& back() const { return data_[size_ - 1]; }

  T* data() noexcept { return data_; }
  const T* data() const noexcept { return data_; }

  // Доступ к итераторам
  iterator begin() noexcept { return iterator(data_); }
  iterator end() noexcept { return iterator(data_ + size_); }
  const_iterator begin() const noexcept { return const_iterator(data_); }
  const_iterator end() const noexcept { return const_iterator(data_ + size_); }

  // Вместимость
  bool empty() const noexcept { return size_ == 0; }
  size_t size() const noexcept { return size_; }

  size_t max_size() const noexcept {
    // Максимальное количество элементов
    size_t max_elements = std::numeric_limits<size_t>::max() / sizeof(T);

    // Ограничение для совместимости с разностью указателей
    return std::min(max_elements,
                    static_cast<size_t>(std::numeric_limits<ptrdiff_t>::max()));
  }

  void reserve(size_t new_capacity) {
    if (new_capacity > capacity_) {
      reallocate(new_capacity);
    }
  }

  size_t capacity() const noexcept { return capacity_; }

  void shrink_to_fit() {
    if (capacity_ > size_) {
      reallocate(size_);
    }
  }

  // Модификаторы
  void clear() noexcept {
    for (size_t i = 0; i < size_; ++i) {
      data_[i].~T();
    }
    size_ = 0;
  }

  iterator insert(const_iterator pos, const T& value) {
    return insert_many(pos, value);
  }

  iterator insert(const_iterator pos, T&& value) {
    return insert_many(pos, std::move(value));
  }

  template <typename... Args>
  iterator insert_many(const_iterator pos, Args&&... args) {
    if (sizeof...(Args) == 0) {
      return iterator(const_cast<T*>(pos.operator->()));
    }

    const size_t index = pos - begin();
    const size_t args_count = sizeof...(Args);

    if (size_ + args_count > capacity_) {
      reserve(std::max(size_ + args_count, capacity_ == 0 ? 1 : capacity_ * 2));
    }

    // Сдвигаем элементы вправо
    for (size_t i = size_ + args_count - 1; i >= index + args_count; --i) {
      new (&data_[i]) T(std::move(data_[i - args_count]));
      data_[i - args_count].~T();
    }

    if constexpr (sizeof...(Args) > 0) {
      // Вставляем все аргументы
      size_t current_index = index;
      auto insert_one = [&](auto&& arg) {
        new (&data_[current_index]) T(std::forward<decltype(arg)>(arg));
        ++current_index;
      };
      // Распаковка всех аргументов
      (insert_one(std::forward<Args>(args)), ...);
    }

    size_ += args_count;
    return iterator(data_ + index);
  }

  iterator erase(const_iterator pos) { return erase(pos, pos + 1); }

  iterator erase(const_iterator first, const_iterator last) {
    if (first == last) return iterator(const_cast<T*>(first.operator->()));

    size_t start_index = first - begin();
    size_t end_index = last - begin();
    size_t count = end_index - start_index;

    // Уничтожаем удаляемые элементы
    for (size_t i = start_index; i < end_index; ++i) {
      data_[i].~T();
    }

    // Сдвигаем оставшиеся элементы влево
    for (size_t i = end_index; i < size_; ++i) {
      new (&data_[i - count]) T(std::move(data_[i]));
      data_[i].~T();
    }

    size_ -= count;
    return iterator(data_ + start_index);
  }

  void push_back(const T& value) { insert_many_back(value); }

  void push_back(T&& value) { insert_many_back(std::move(value)); }

  template <typename... Args>
  void insert_many_back(Args&&... args) {
    insert_many(end(), std::forward<Args>(args)...);
  }

  void pop_back() {
    if (size_ > 0) {
      data_[size_ - 1].~T();
      --size_;
    }
  }

  void swap(s21_vector& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
};
}  // namespace s21

#endif  // S21_VECTOR_H