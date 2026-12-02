#pragma once
#include <memory>
#include <cstddef>
#include <ostream>
#include "employee.hpp"

class Selection {
    std::unique_ptr<std::weak_ptr<const Employee>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    void reserve(std::size_t new_capacity);
    void swap(Selection& other) noexcept;

    public:
    Selection() = default;
    ~Selection() = default;
    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;
    void push_back(std::weak_ptr<const Employee>);
    std::size_t size() const noexcept {return size_;}
    std::size_t capacity() const noexcept {return capacity_;}
    bool empty() const noexcept {return size_ == 0;}
    std::weak_ptr<const Employee> operator[](std::size_t index) const;
    


};

std::ostream& operator<<(std::ostream& os, const Selection& selection);