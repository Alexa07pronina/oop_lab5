#include <utility>
#include "tree.hpp"

struct EmployeeTree::Node{
    std::shared_ptr<const Employee> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    Node(const Employee& employee) : data(std::make_shared<const Employee>(employee)){}
    std::size_t height() const noexcept {
        return 1 + std::max(left ? left->height() : 0, right ? right->height() : 0);
    }
};


EmployeeTree::EmployeeTree() = default;
EmployeeTree::~EmployeeTree() = default;

EmployeeTree::EmployeeTree(EmployeeTree&& other) noexcept 
    : root_(std::move(other.root_)), size_(std::exchange(other.size_,0)) {}

EmployeeTree& EmployeeTree::operator=(EmployeeTree&& other) noexcept {
    if (this == &other) return *this;
    root_ = std::move(other.root_);
    size_ = std::exchange(other.size_,0);
    return *this;
}

std::unique_ptr<EmployeeTree::Node>& EmployeeTree::find_pos(std::unique_ptr<Node>& node, const Employee& employee){
    if (node == nullptr) return node;
    else if (*node->data < employee) return find_pos(node->right, employee);
    else if (employee < *node->data) return find_pos(node->left, employee);
    else return node;

}

std::unique_ptr<EmployeeTree::Node>& EmployeeTree::find_min(std::unique_ptr<Node>& node) {
    if (!node->left) return node;
    return find_min(node->left);
}

bool EmployeeTree::insert(const Employee& employee){
    std::unique_ptr<Node>& node = find_pos(root_, employee);
    if (node) return false;

    node = std::make_unique<Node>(employee);
    size_++;
    return true;
    
}

std::weak_ptr<const Employee> EmployeeTree::find(const Employee& employee) const{
    const Node* node = root_.get();
    while(node && *node->data != employee){
        if (*node->data < employee) node = node->right.get();
        else  node = node->left.get();
    }
    if (!node) return {};
    return node->data;
}

std::size_t EmployeeTree::height() const noexcept{
    if (!root_) return 0;
    return root_->height();
}

void EmployeeTree::select_impl(
    const std::unique_ptr<Node>& node, const Criterion* criterion, 
    Selection& selection, bool reverse) const 
    {
    if (!node) return;
    select_impl(reverse ? node->right : node->left, criterion, selection, reverse);
    if (!criterion || criterion->matches(*node->data)) selection.push_back(node->data);
    select_impl(reverse ? node->left : node->right, criterion, selection, reverse);
}

Selection EmployeeTree::select(const Criterion& criterion) const {
    Selection selection;
    select_impl(root_, &criterion, selection, false);
    return selection;
}

Selection EmployeeTree::inorder() const {
    Selection selection;
    select_impl(root_, nullptr, selection, false);
    return selection;
}
Selection EmployeeTree::reverse_inorder() const{
    Selection selection;
    select_impl(root_, nullptr, selection, true);
    return selection;
}

bool EmployeeTree::erase(const Employee& employee) {
    auto& node = find_pos(root_, employee);
    if (!node) return false;

    if (!node->left) {
        auto temp = std::move(node->right);
        node = std::move(temp);
    }
    else if (!node->right) {
        auto temp = std::move(node->left);
        node = std::move(temp);
    }
    else {
        auto& successor = find_min(node->right);
        node->data = std::move(successor->data);

        auto temp = std::move(successor->right);
        successor = std::move(temp);
    }
    size_--;
    return true;
}