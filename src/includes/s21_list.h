#ifndef S21_LIST_H
#define S21_LIST_H

#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <limits>
#include <memory>
#include <stdexcept>

template <typename T>
class s21_list {
  friend class iterator;
  friend class const_iterator;

 private:
  struct Node {
    T data;
    Node* next;
    Node* prev;

    Node(Node* n = nullptr, Node* p = nullptr, const T& value = T())
        : data(value), next(n), prev(p) {}

    Node(Node* n = nullptr, Node* p = nullptr, T&& value = T())
        : data(std::move(value)), next(n), prev(p) {}
  };

  Node* head_;
  Node* tail_;
  size_t size_;

  void clear_nodes() noexcept {
    while (head_) {
      Node* temp = head_;
      head_ = head_->next;
      delete temp;
    }
    tail_ = nullptr;
    size_ = 0;
  }

  void copy_nodes(const s21_list& other) {
    for (const auto& item : other) {
      push_back(item);
    }
  }

 public:
  // Итераторы
  class iterator {
    friend class s21_list<T>;  // Дружественный доступ
   private:
    Node* node_;
    s21_list* container_;

   public:
    using value_type = T;
    using reference = T&;
    using pointer = T*;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    explicit iterator(Node* node = nullptr, s21_list* container = nullptr)
        : node_(node), container_(container) {}

    reference operator*() const { return node_->data; }
    pointer operator->() const { return &node_->data; }

    iterator& operator++() {
      node_ = node_->next;
      return *this;
    }

    iterator operator++(int) {
      iterator temp = *this;
      node_ = node_->next;
      return temp;
    }

    iterator& operator--() {
      if (node_) {
        node_ = node_->prev;
      } else if (container_) {
        node_ = container_->tail_;
      }
      return *this;
    }

    iterator operator--(int) {
      iterator temp = *this;
      operator--();
      return temp;
    }

    bool operator==(const iterator& other) const {
      return node_ == other.node_;
    }
    bool operator!=(const iterator& other) const {
      return node_ != other.node_;
    }
  };

  class const_iterator {
    friend class s21_list<T>;  // Дружественный доступ
   private:
    const Node* node_;
    const s21_list* container_;

   public:
    using value_type = const T;
    using reference = const T&;
    using pointer = const T*;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    explicit const_iterator(const Node* node = nullptr,
                            const s21_list* container = nullptr)
        : node_(node), container_(container) {}
    const_iterator(const iterator& it)
        : node_(it.node_), container_(it.container_) {}

    reference operator*() const { return node_->data; }
    pointer operator->() const { return &node_->data; }

    const_iterator& operator++() {
      node_ = node_->next;
      return *this;
    }

    const_iterator operator++(int) {
      const_iterator temp = *this;
      node_ = node_->next;
      return temp;
    }

    const_iterator& operator--() {
      if (node_) {
        node_ = node_->prev;
      } else if (container_) {
        node_ = container_->tail_;
      }
      return *this;
    }

    const_iterator operator--(int) {
      const_iterator temp = *this;
      operator--();
      return temp;
    }

    bool operator==(const const_iterator& other) const {
      return node_ == other.node_;
    }
    bool operator!=(const const_iterator& other) const {
      return node_ != other.node_;
    }
  };

  // Конструкторы
  s21_list() : head_(nullptr), tail_(nullptr), size_(0) {}

  explicit s21_list(size_t count, const T& value = T()) : s21_list() {
    for (size_t i = 0; i < count; ++i) {
      push_back(value);
    }
  }

  template <std::input_iterator InputIt>
  s21_list(InputIt first, InputIt last) : s21_list() {
    for (; first != last; ++first) {
      push_back(*first);
    }
  }

  s21_list(std::initializer_list<T> init)
      : s21_list(init.begin(), init.end()) {}

  // Конструктор копирования
  s21_list(const s21_list& other) : s21_list() { copy_nodes(other); }

  // Конструктор перемещения
  s21_list(s21_list&& other) noexcept
      : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
  }

  // Деструктор
  ~s21_list() { clear_nodes(); }

  // Операторы присваивания
  s21_list& operator=(const s21_list& other) {
    if (this != &other) {
      clear_nodes();
      copy_nodes(other);
    }
    return *this;
  }

  s21_list& operator=(s21_list&& other) noexcept {
    if (this != &other) {
      clear_nodes();
      head_ = other.head_;
      tail_ = other.tail_;
      size_ = other.size_;
      other.head_ = nullptr;
      other.tail_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  s21_list& operator=(std::initializer_list<T> init) {
    s21_list temp(init);
    swap(temp);
    return *this;
  }

  // Доступ к элементам
  T& front() { return head_->data; }
  const T& front() const { return head_->data; }

  T& back() { return tail_->data; }
  const T& back() const { return tail_->data; }

  // Доступ к итераторам
  iterator begin() noexcept { return iterator(head_, this); }
  iterator end() noexcept { return iterator(nullptr, this); }

  const_iterator begin() const noexcept { return const_iterator(head_, this); }
  const_iterator end() const noexcept { return const_iterator(nullptr, this); }

  // Вместимость
  bool empty() const noexcept { return size_ == 0; }
  size_t size() const noexcept { return size_; }
  size_t max_size() const noexcept {
    return std::numeric_limits<size_t>::max() / sizeof(Node);
  }

  // Модификаторы
  void clear() noexcept { clear_nodes(); }

  iterator insert(const_iterator pos, const T& value) {
    return insert_many(pos, value);
  }

  iterator insert(const_iterator pos, T&& value) {
    return insert_many(pos, std::move(value));
  }

  iterator erase(const_iterator pos) {
    Node* current = const_cast<Node*>(pos.node_);

    if (!current) {
      return end();
    }

    Node* next = current->next;

    if (current->prev) {
      current->prev->next = current->next;
    } else {
      head_ = current->next;
    }

    if (current->next) {
      current->next->prev = current->prev;
    } else {
      tail_ = current->prev;
    }
    // Компилятор автоматически делает неявно сгенерированный деструктор!
    // для T data;, data.~T();;
    // next и prev - указатели, не требуют деструкторов
    delete current;
    --size_;
    return iterator(next, this);
  }

  void push_back(const T& value) { insert_many(end(), value); }

  void push_back(T&& value) { insert_many(end(), std::move(value)); }

  void pop_back() {
    if (tail_) {
      erase(--end());
    }
  }

  void push_front(const T& value) { insert_many(begin(), value); }

  void push_front(T&& value) { insert_many(begin(), std::move(value)); }

  void pop_front() {
    if (head_) {
      erase(begin());
    }
  }

  void swap(s21_list& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
  }

  friend void swap(s21_list& lhs, s21_list& rhs) noexcept { lhs.swap(rhs); }

  template <typename... Args>
  iterator insert_many(const_iterator pos, Args&&... args) {
    if (sizeof...(Args) == 0) {
      return iterator(const_cast<Node*>(pos.node_), this);
    }

    // const_cast снимает const квалификатор
    // Позволяет работать с узлом как с non-const
    Node* current = const_cast<Node*>(pos.node_);
    Node* new_node = nullptr;

    if constexpr (sizeof...(Args) > 0) {
      // Лямбда для вставки одного элемента
      auto insert_one = [&](auto&& arg) {
        if (current == head_) {
          // Вставка в начало
          new_node = new Node(head_, nullptr, std::forward<decltype(arg)>(arg));
          if (head_) head_->prev = new_node;
          head_ = new_node;
          if (!tail_) tail_ = new_node;
        } else if (!current) {
          // Вставка в конец
          new_node = new Node(nullptr, tail_, std::forward<decltype(arg)>(arg));
          if (tail_) tail_->next = new_node;
          tail_ = new_node;
          if (!head_) head_ = new_node;
        } else {
          // Вставка в середину
          new_node = new Node(current, current->prev,
                              std::forward<decltype(arg)>(arg));
          current->prev->next = new_node;
          current->prev = new_node;
        }

        ++size_;
      };

      // Распаковка всех аргументов - создаем узел для каждого
      (insert_one(std::forward<Args>(args)), ...);
    }

    return iterator(new_node, this);
  }

  template <typename... Args>
  void insert_many_back(Args&&... args) {
    insert_many(end(), std::forward<Args>(args)...);
  }

  template <typename... Args>
  void insert_many_front(Args&&... args) {
    insert_many(begin(), std::forward<Args>(args)...);
  }

  // Операции

  void merge(s21_list& other) { merge(other, std::less<T>()); }

  template <typename Compare>
  void merge(s21_list& other, Compare comp) {
    if (this == &other) return;

    iterator it1 = begin();
    iterator it2 = other.begin();

    while (it1 != end() && it2 != other.end()) {
      if (comp(*it2, *it1)) {
        auto next = it2;
        ++next;
        splice(it1, other, it2);
        it2 = next;
      } else {
        ++it1;
      }
    }

    if (!other.empty()) {
      splice(end(), other);
    }
  }

  void splice(const_iterator pos, s21_list& other) {
    splice(pos, other, other.begin(), other.end());
  }

  void splice(const_iterator pos, s21_list& other, const_iterator it) {
    splice(pos, other, it, std::next(it));
  }

  void splice(const_iterator pos, s21_list& other, const_iterator first,
              const_iterator last) {
    if (first == last) return;

    // Подсчитываем количество перемещаемых элементов
    size_t count = 0;
    for (auto it = first; it != last; ++it) {
      ++count;
    }

    // Получаем первую и последнюю ноду котрые уйдут из other
    Node* first_node = const_cast<Node*>(first.node_);

    Node* last_node;
    if (last.node_) {
      --last;
      last_node = const_cast<Node*>(last.node_);

    } else {
      last_node = other.tail_;
    }

    // Удаляем элементы из other
    if (first_node->prev) {
      first_node->prev->next = last_node->next;
    } else {
      other.head_ = last_node->next;
    }

    if (last_node->next) {
      last_node->next->prev = first_node->prev;
    } else {
      other.tail_ = first_node->prev;
    }

    // Вставляем элементы в this
    Node* pos_node = const_cast<Node*>(pos.node_);
    if (pos_node == head_) {
      // Вставка в начало
      last_node->next = head_;
      first_node->prev = nullptr;

      if (head_) head_->prev = last_node;
      head_ = first_node;

      if (!tail_) tail_ = last_node;

    } else if (!pos_node) {
      // Вставка в конец
      if (tail_) tail_->next = first_node;
      last_node->next = nullptr;
      tail_ = last_node;

      if (!head_) head_ = first_node;

    } else if (head_ == nullptr) {
      // Вставка в самого себя this == &other
      first_node->prev = nullptr;
      head_ = first_node;

      last_node->next = nullptr;
      tail_ = last_node;

    } else {
      // Вставка в середину
      pos_node->prev->next = first_node;
      first_node->prev = pos_node->prev;

      last_node->next = pos_node;
      pos_node->prev = last_node;
    }

    size_ += count;
    other.size_ -= count;
  }

  void reverse() noexcept {
    if (size_ < 2) return;

    Node* current = head_;
    while (current) {
      std::swap(current->prev, current->next);
      current = current->prev;
    }
    std::swap(head_, tail_);
  }

  void unique() {
    if (size_ < 2) return;

    auto it = begin();
    auto next = std::next(it);

    while (next != end()) {
      if (*it == *next) {
        next = erase(next);
      } else {
        it = next;
        ++next;
      }
    }
  }

  void sort() { sort(std::less<T>()); }

  template <typename Compare>
  void sort(Compare comp) {
    if (size_ < 2) return;

    // Простая сортировка вставками
    for (auto i = std::next(begin()); i != end(); ++i) {
      auto key = *i;
      auto j = i;

      while (j != begin() && comp(key, *std::prev(j))) {
        *j = *std::prev(j);
        --j;
      }
      *j = key;
    }
  }
};

#endif  // S21_LIST_H