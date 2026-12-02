#include <utility>
#include <stdexcept>
#include "selection.hpp"

void Selection::swap(Selection& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Selection::reserve(std::size_t new_capacity){
    if (new_capacity <= capacity_) return;

    auto temp = std::make_unique<std::weak_ptr<const Employee>[]>(new_capacity);
    for (std::size_t i=0; i<size_; i++) {
        temp[i] = data_[i];
    }
    data_ = std::move(temp);
    capacity_ = new_capacity;

}

Selection::Selection(const Selection& other) : size_(other.size_), capacity_(other.capacity_){
    if (capacity_ > 0) data_ = std::make_unique<std::weak_ptr<const Employee>[]>(capacity_);
    for (std::size_t i=0; i<size_; i++) {
        data_[i] = other.data_[i];
    }
}

Selection::Selection(Selection&& other) noexcept : 
    data_(std::move(other.data_)), size_(std::exchange(other.size_, 0)), capacity_(std::exchange(other.capacity_, 0)) 
    {}

Selection& Selection::operator=(const Selection& other) {
    Selection temp(other);
    swap(temp);
    return *this;
}

Selection& Selection::operator=(Selection&& other) noexcept {
    if (this == &other) return *this;
    data_ = std::move(other.data_);
    size_ = std::exchange(other.size_, 0);
    capacity_ = std::exchange(other.capacity_, 0);
    return *this;
}

void Selection::push_back(std::weak_ptr<const Employee> w_ptr){
    if (size_ + 1 > capacity_) reserve(capacity_ == 0 ? 1 : 2*capacity_);
    data_[size_++] = std::move(w_ptr);
}

std::weak_ptr<const Employee> Selection::operator[](std::size_t index) const {
    if (size_ <= index) throw std::out_of_range("Index out of range");
    return data_[index];
}

std::ostream& operator<<(std::ostream& os, const Selection& selection){
    os << "Размер выборки: " << selection.size() << std::endl;
    for(std::size_t i=0; i<selection.size(); i++)
    {
        auto ptr = selection[i].lock();
        if (!ptr) os << "[expired]\n";
        else os << *ptr << std::endl;
    }
    return os;
}