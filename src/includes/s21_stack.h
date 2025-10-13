#pragma once
#include "s21_list.h" // Используется как контейнер по умолчанию
#include <utility>               // Для std::move
#include <cstddef>               // Для size_t

namespace s21 {

    template <typename T, class Container = s21::list<T>>
    class stack {
    private:
        Container container_; 
    
    public:

        stack() : container_() {}

        explicit stack(const Container& cont) : container_(cont) {}

        explicit stack(Container&& cont) : container_(std::move(cont)) {}

        stack(const stack& other) : container_(other.container_) {}

        stack(stack&& other) noexcept : container_(std::move(other.container_)) {}

        stack(std::initializer_list<T> const& init) : container_(init) {}

        ~stack() {}

        
        stack& operator=(const stack& other) {
            container_ = other.container_;
            return *this;
        }

        stack& operator=(stack&& other) noexcept {
            container_ = std::move(other.container_);
            return *this;
        }

        T& top() {
            return container_.back();
        }

        const T& top() const {
            return container_.back();
        }


        void push(const T& value) {
            container_.push_back(value);
        }

        template<typename... Args>
        void emplace(Args&&... args) {
            container_.emplace_back(std::forward<Args>(args)...);
        }

        void pop() {
            container_.pop_back();
        }

        size_t size() const noexcept {
            return container_.size();
        }

        bool empty() const noexcept {
            return container_.empty();
        }

        void swap(stack& other) noexcept {
            std::swap(container_, other.container_);
        }

        template <typename... Args>
  void insert_many_back(Args&&... args) {
    container_.insert_many_back(std::forward<Args>(args)...);
  }

    };

    
}