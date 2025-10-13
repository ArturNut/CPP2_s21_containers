#pragma once
#include "s21_list.h"
#include <utility>
#include <initializer_list>

namespace s21 {

    template <typename T, class Container = s21::list<T>>
    class queue {
    public:
        using container_type = Container;
        using value_type = typename Container::value_type;
        using size_type = typename Container::size_type;
        using reference = typename Container::reference;
        using const_reference = typename Container::const_reference;

    private:
        container_type container_;

    public:
        // --- Конструкторы и Деструктор ---
        queue() : container_() {}
        
        queue(std::initializer_list<value_type> const &items) : container_(items) {}

        explicit queue(const container_type& cont) : container_(cont) {}
        explicit queue(container_type&& cont) : container_(std::move(cont)) {}
        queue(const queue& other) : container_(other.container_) {}
        queue(queue&& other) noexcept : container_(std::move(other.container_)) {}
        ~queue() {}

        // --- Оператор присваивания ---
        queue& operator=(const queue& other) {
            if (this != &other) {
                container_ = other.container_;
            }
            return *this;
        }
        queue& operator=(queue&& other) noexcept {
            if (this != &other) {
                container_ = std::move(other.container_);
            }
            return *this;
        }

        // --- Методы доступа ---
        reference front() { return container_.front(); }
        const_reference front() const { return container_.front(); }
        reference back() { return container_.back(); }
        const_reference back() const { return container_.back(); }

        // --- Методы проверки наполненности ---
        bool empty() const noexcept { return container_.empty(); }
        size_type size() const noexcept { return container_.size(); }

        // --- Методы изменения ---
        void push(const_reference value) {
            container_.push_back(value);
        }
        void pop() {
            container_.pop_front();
        }
        
        // --- ИСПРАВЛЕННЫЙ МЕТОД ---
        void swap(queue& other) noexcept {
            std::swap(container_, other.container_);
        }

        template<typename... Args>
        void insert_many_back(Args&&... args) {
            container_.insert_many_back(std::forward<Args>(args)...);
        }
    };
}