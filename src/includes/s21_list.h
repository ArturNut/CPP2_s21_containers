#pragma once
#include <cstddef>         
#include <utility>         
#include <initializer_list>
#include <stdexcept>    
#include <limits>      
#include <functional>     
#include <iterator>     
#include <algorithm>     

namespace s21
{

  template <typename T>
  class list
  {
  private:
    struct Node
    {
      T value;
      Node *prev;
      Node *next;

      template <typename... Args>
      Node(Node *p, Node *n, Args &&...args)
          : value(std::forward<Args>(args)...), prev(p), next(n) {}
    };

    Node *tail;
    Node *head;
    size_t count;

  public:
    using value_type = T;
    using reference = T &;
    using const_reference = const T &;
    using size_type = size_t;

    class list_const_iterator
    {
    public:
      using iterator_category = std::bidirectional_iterator_tag;
      using difference_type = std::ptrdiff_t;
      using pointer = const T *;
      using value_type = T;
      using reference = const T &;

      list_const_iterator(Node *ptr = nullptr, const list *container = nullptr) : node_ptr(ptr), container_ptr(container) {}

      const_reference operator*() const
      {
        if (!node_ptr)
          throw std::out_of_range("Iterator out of range");
        return node_ptr->value;
      }

      pointer operator->() const
      {
        return &(node_ptr->value);
      }

      list_const_iterator &operator++()
      {
        if (node_ptr)
          node_ptr = node_ptr->next;
        return *this;
      }

      list_const_iterator operator++(int)
      {
        list_const_iterator temp = *this;
        ++(*this);
        return temp;
      }

      list_const_iterator &operator--()
      {
        if (node_ptr)
        {
          node_ptr = node_ptr->prev;
        }
        else if (container_ptr)
        {
          node_ptr = container_ptr->tail;
        }
        return *this;
      }

      list_const_iterator operator--(int)
      {
        list_const_iterator temp = *this;
        --(*this);
        return temp;
      }

      bool operator!=(const list_const_iterator &other) const
      {
        return node_ptr != other.node_ptr;
      }

      bool operator==(const list_const_iterator &other) const
      {
        return node_ptr == other.node_ptr;
      }

    protected:
      Node *node_ptr;
      const list *container_ptr;
      friend class list;
    };

    class list_iterator : public list_const_iterator
    {
    public:
      using iterator_category = std::bidirectional_iterator_tag;
      using difference_type = std::ptrdiff_t;
      using pointer = T *;
      using value_type = T;
      using reference = T &;

      list_iterator(Node *ptr = nullptr, const list *container = nullptr) : list_const_iterator(ptr, container) {}

      reference operator*()
      {
        return const_cast<reference>(list_const_iterator::operator*());
      }

      pointer operator->()
      {
        return const_cast<pointer>(list_const_iterator::operator->());
      }
    };

    using iterator = list_iterator;
    using const_iterator = list_const_iterator;

    list() : tail(nullptr), head(nullptr), count(0) {}

    explicit list(size_type n) : list()
    {
      for (size_type i = 0; i < n; i++)
      {
        push_back(T());
      }
    }

    list(size_type n, const_reference value) : list()
    {
      for (size_type i = 0; i < n; i++)
      {
        push_back(value);
      }
    }

    list(std::initializer_list<value_type> const &items) : list()
    {
      for (const_reference item : items)
      {
        push_back(item);
      }
    }

    list(const list &other) : list()
    {
      for (auto it = other.cbegin(); it != other.cend(); it++)
      {
        push_back(*it);
      }
    }

    list(list &&other) noexcept : tail(other.tail), head(other.head), count(other.count)
    {
      other.head = nullptr;
      other.tail = nullptr;
      other.count = 0;
    }

    ~list()
    {
      clear();
    }

    list &operator=(const list &other)
    {
      if (this != &other)
      {
        list temp(other);
        this->swap(temp);
      }
      return *this;
    }

    list &operator=(list &&other) noexcept
    {
      if (this != &other)
      {
        clear();
        this->swap(other);
      }
      return *this;
    }

    const_reference front() const
    {
      if (!head)
        throw std::out_of_range("front() called on empty list");
      return head->value;
    }

    reference front()
    {
      if (!head)
        throw std::out_of_range("front() called on empty list");
      return head->value;
    }

    const_reference back() const
    {
      if (!tail)
        throw std::out_of_range("back() called on empty list");
      return tail->value;
    }

    reference back()
    {
      if (!tail)
        throw std::out_of_range("back() called on empty list");
      return tail->value;
    }

    iterator begin() noexcept { return iterator(head, this); }
    iterator end() noexcept { return iterator(nullptr, this); }
    const_iterator begin() const noexcept { return const_iterator(head, this); }
    const_iterator end() const noexcept { return const_iterator(nullptr, this); }
    const_iterator cbegin() const noexcept { return const_iterator(head, this); }
    const_iterator cend() const noexcept { return const_iterator(nullptr, this); }

    bool empty() const noexcept { return count == 0; }
    size_type size() const noexcept { return count; }
    size_type max_size() const noexcept
    {
      return std::allocator_traits<std::allocator<Node>>::max_size(std::allocator<Node>());
    }

    void clear() noexcept
    {
      while (head != nullptr)
      {
        Node *temp = head;
        head = head->next;
        delete temp;
      }
      tail = nullptr;
      count = 0;
    }

    iterator insert(const_iterator pos, const_reference value)
    {
      Node *current_node = pos.node_ptr;
      if (current_node == head)
      {
        push_front(value);
        return begin();
      }
      if (current_node == nullptr)
      {
        push_back(value);
        return iterator(tail, this);
      }
      Node *newNode = new Node(current_node->prev, current_node, value);
      current_node->prev->next = newNode;
      current_node->prev = newNode;
      count++;
      return iterator(newNode, this);
    }

    iterator erase(const_iterator pos)
    {
      Node *node_to_delete = pos.node_ptr;
      if (node_to_delete == nullptr)
        return end();
      Node *next_node = node_to_delete->next;
      if (node_to_delete->prev != nullptr)
      {
        node_to_delete->prev->next = next_node;
      }
      else
      {
        head = next_node;
      }
      if (next_node != nullptr)
      {
        next_node->prev = node_to_delete->prev;
      }
      else
      {
        tail = node_to_delete->prev;
      }
      delete node_to_delete;
      count--;
      return iterator(next_node, this);
    }

    void push_back(const_reference value)
    {
      Node *newNode = new Node(tail, nullptr, value);
      if (head == nullptr)
      {
        head = tail = newNode;
      }
      else
      {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
      }
      count++;
    }

    void pop_back()
    {
      if (tail == nullptr)
        return;
      Node *temp = tail;
      if (head == tail)
      {
        head = tail = nullptr;
      }
      else
      {
        tail = tail->prev;
        tail->next = nullptr;
      }
      delete temp;
      count--;
    }

    void push_front(const_reference value)
    {
      Node *newNode = new Node(nullptr, head, value);
      if (head == nullptr)
      {
        head = tail = newNode;
      }
      else
      {
        head->prev = newNode;
        head = newNode;
      }
      count++;
    }

    void pop_front()
    {
      if (head == nullptr)
        return;
      Node *temp = head;
      if (head == tail)
      {
        head = tail = nullptr;
      }
      else
      {
        head = head->next;
        head->prev = nullptr;
      }
      delete temp;
      count--;
    }

    void swap(list &other) noexcept
    {
      std::swap(head, other.head);
      std::swap(tail, other.tail);
      std::swap(count, other.count);
    }

    void merge(list &other)
    {
      merge(other, std::less<T>());
    }

    template <class Compare>
    void merge(list &other, Compare comp)
    {
      if (this == &other || other.empty())
        return;
      if (this->empty())
      {
        swap(other);
        return;
      }
      iterator this_it = begin();
      while (this_it != end() && !other.empty())
      {
        if (comp(*(other.begin()), *this_it))
        {
          Node *move_node = other.head;
          other.head = other.head->next;
          if (other.head)
            other.head->prev = nullptr;
          else
            other.tail = nullptr;
          other.count--;
          move_node->next = this_it.node_ptr;
          move_node->prev = this_it.node_ptr->prev;
          if (this_it.node_ptr->prev)
            this_it.node_ptr->prev->next = move_node;
          else
            head = move_node;
          this_it.node_ptr->prev = move_node;
          count++;
        }
        else
        {
          this_it++;
        }
      }
      if (!other.empty())
        splice(this->cend(), other);
    }

    void splice(const_iterator pos, list &other)
    {
      if (this == &other || other.empty())
        return;
      splice(pos, other, other.begin(), other.end());
    }

    void splice(const_iterator pos, list &other, const_iterator it)
    {
      if (it.node_ptr == nullptr)
        return;
      auto next = it;
      next++;
      splice(pos, other, it, next);
    }

    void splice(const_iterator pos, list &other, const_iterator first, const_iterator last)
    {
      if (first == last)
        return;

      size_type splice_count = std::distance(first, last);
      Node *first_node = first.node_ptr;
      Node *last_node = (last.node_ptr == nullptr) ? other.tail : last.node_ptr->prev;

      if (this != &other)
      {
        if (first_node->prev)
          first_node->prev->next = last_node->next;
        else
          other.head = last_node->next;
        if (last_node->next)
          last_node->next->prev = first_node->prev;
        else
          other.tail = first_node->prev;
        other.count -= splice_count;
      }
      else
      {
        if (first_node->prev)
          first_node->prev->next = last_node->next;
        if (last_node->next)
          last_node->next->prev = first_node->prev;
      }

      Node *insert_pos = pos.node_ptr;
      if (insert_pos == nullptr)
      {
        if (tail)
          tail->next = first_node;
        else
          head = first_node;
        first_node->prev = tail;
        tail = last_node;
        last_node->next = nullptr;
      }
      else
      {
        Node *prev_node = insert_pos->prev;
        first_node->prev = prev_node;
        last_node->next = insert_pos;
        if (prev_node)
          prev_node->next = first_node;
        else
          head = first_node;
        insert_pos->prev = last_node;
      }
      if (this != &other)
        count += splice_count;
    }

    void reverse() noexcept
    {
      if (size() < 2)
        return;
      Node *current = head;
      std::swap(head, tail);
      while (current != nullptr)
      {
        std::swap(current->prev, current->next);
        current = current->prev;
      }
    }

    void unique()
    {
      if (count < 2)
        return;
      iterator current = begin();
      iterator next = current;
      next++;
      while (next != end())
      {
        if (*current == *next)
        {
          next = erase(next);
        }
        else
        {
          current++;
          next++;
        }
      }
    }

    void sort()
    {
      sort(std::less<T>());
    }

    template <class Compare>
    void sort(Compare comp)
    {
      if (count < 2)
        return;
      head = mergeSort(head, comp);
      if (head)
      {
        head->prev = nullptr;
        Node *current = head;
        while (current && current->next)
        {
          current->next->prev = current;
          current = current->next;
        }
        tail = current;
      }
    }

  private:
    template <class Compare>
    Node *mergeSort(Node *start, Compare &comp)
    {
      if (!start || !start->next)
        return start;
      Node *second = split(start);
      start = mergeSort(start, comp);
      second = mergeSort(second, comp);
      return mergeSorted(start, second, comp);
    }

    Node *split(Node *start)
    {
      Node *fast = start;
      Node *slow = start;
      while (fast->next && fast->next->next)
      {
        slow = slow->next;
        fast = fast->next->next;
      }
      Node *temp = slow->next;
      slow->next = nullptr;
      return temp;
    }

    template <class Compare>
    Node *mergeSorted(Node *first, Node *second, Compare &comp)
    {
      if (!first)
        return second;
      if (!second)
        return first;
      if (comp(second->value, first->value))
      {
        second->next = mergeSorted(first, second->next, comp);
        second->next->prev = second;
        second->prev = nullptr;
        return second;
      }
      else
      {
        first->next = mergeSorted(first->next, second, comp);
        first->next->prev = first;
        first->prev = nullptr;
        return first;
      }
    }

  public:
    template <typename... Args>
    iterator insert_many(const_iterator pos, Args &&...args)
    {
      if (sizeof...(args) == 0)
        return iterator(pos.node_ptr, this);
      (insert(pos, std::forward<Args>(args)), ...);
      auto it = iterator(pos.node_ptr, this);
      for (size_t i = 0; i < sizeof...(args); i++)
      {
        if (it != begin())
          it--;
      }
      return it;
    }

    template <typename... Args>
    void insert_many_back(Args &&...args)
    {
      (push_back(std::forward<Args>(args)), ...);
    }

    template <typename... Args>
    void insert_many_front(Args &&...args)
    {
      std::initializer_list<value_type> items = {std::forward<Args>(args)...};
      for (auto it = items.end(); it != items.begin();)
      {
        it--; 
        push_front(*it);
      } 
    }
  };

  template <typename T>
  void swap(list<T> &lhs, list<T> &rhs) noexcept
  {
    lhs.swap(rhs);
  }
}