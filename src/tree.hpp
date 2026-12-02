#pragma once
#include <cstddef>
#include <memory>
#include "employee.hpp"
#include "selection.hpp"
#include "criterion.hpp"

class EmployeeTree {
    private:
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;

    std::unique_ptr<Node>& find_pos(std::unique_ptr<Node>& node, const Employee& employee);
    void select_impl(const std::unique_ptr<Node>& node, const Criterion* criterion, Selection& selection, bool reverse) const;
    std::unique_ptr<Node>& find_min(std::unique_ptr<Node>& node);

    public:
    EmployeeTree();
    ~EmployeeTree();
    EmployeeTree(const EmployeeTree& other) = delete;
    EmployeeTree& operator=(const EmployeeTree& other) = delete;
    EmployeeTree(EmployeeTree&& other) noexcept;
    EmployeeTree& operator=(EmployeeTree&& other) noexcept;

    bool insert(const Employee& employee);
    std::weak_ptr<const Employee> find(const Employee& employee) const;
    std::size_t size() const noexcept {return size_;}
    std::size_t height() const noexcept;
    Selection select(const Criterion& criterion) const;
    Selection inorder() const;
    Selection reverse_inorder() const;
    bool erase(const Employee& employee);

};