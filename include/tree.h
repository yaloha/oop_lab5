#pragma once

#include <cstddef>
#include <memory>

#include "criteria.h"
#include "order.h"
#include "selection.h"

class Tree final {
    struct Node;

    size_t size_ = 0;
    std::unique_ptr<Node> root_;

    static size_t calc_height(const Node* node) noexcept;

public:
    Tree() = default;
    ~Tree();

    Tree(const Tree&) = delete;
    Tree& operator=(const Tree&) = delete;
    Tree(Tree&& other) noexcept;
    Tree& operator=(Tree&& other) noexcept;

    bool insert(std::shared_ptr<Order> order);

    std::weak_ptr<Order> find(const Order& pattern) const noexcept;

    size_t size() const noexcept { return size_; }
    size_t height() const noexcept;
};