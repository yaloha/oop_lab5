#include "tree.h"
#include <algorithm>
#include <utility>

struct Tree::Node final {
    std::shared_ptr<Order> order_;
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;

    explicit Node(std::shared_ptr<Order> order)
        : order_(std::move(order)) {}
};

Tree::~Tree() = default;

Tree::Tree(Tree&& other) noexcept
    : size_(std::exchange(other.size_, 0)),
      root_(std::move(other.root_)) {}

Tree& Tree::operator=(Tree&& other) noexcept {
    if (this != &other) {
        size_ = std::exchange(other.size_, 0);
        root_ = std::move(other.root_);
    }
    return *this;
}

size_t Tree::calc_height(const Node* node) noexcept {
    if (!node) return 0;
    size_t l_h = calc_height(node->left_.get());
    size_t r_h = calc_height(node->right_.get());
    return 1 + (l_h > r_h ? l_h : r_h);
}

size_t Tree::height() const noexcept {
    return calc_height(root_.get());
}

bool Tree::insert(std::shared_ptr<Order> order) {
    if (!order) return false;

    // 1. Если дерево пустое — новый узел становится корнем
    if (!root_) {
        root_ = std::make_unique<Node>(std::move(order));
        ++size_;
        return true;
    }

    // 2. Ищем подходящего родителя
    Node* curr = root_.get();
    Node* parent = nullptr;

    while (curr) {
        parent = curr;
        if (*order < *(curr->order_)) {
            curr = curr->left_.get();
        } else if (*order > *(curr->order_)) {
            curr = curr->right_.get();
        } else {
            return false; // Дубликат
        }
    }

    // 3. Прикрепляем новый узел к найденному родителю
    if (*order < *(parent->order_)) {
        parent->left_ = std::make_unique<Node>(std::move(order));
    } else {
        parent->right_ = std::make_unique<Node>(std::move(order));
    }

    ++size_;
    return true;
}


std::weak_ptr<Order> Tree::find(const Order& pattern) const noexcept {
    const Node* curr = root_.get();
    while (curr) {
        const Order& current_order = *(curr->order_);

        if (pattern < current_order) {
            curr = curr->left_.get();
        } else if (pattern > current_order) {
            curr = curr->right_.get();
        } else {
            return curr->order_;
        }
    }
    return {};
}
