#pragma once

#include <compare>
#include <cstdint>
#include <iosfwd>
#include <string>

class Order final {
    inline static uint64_t next_id_ = 0;
    inline static uint64_t live_ones_ = 0;

    uint64_t id_ = 0;
    uint64_t client_id_;
    uint32_t price_;
    std::string status_;

public:
    Order() = delete;
    Order(uint64_t client_id, uint32_t price, const std::string &status) :
        id_(++next_id_), client_id_(client_id), price_(price), status_(status) { live_ones_++; }
    ~Order() { --live_ones_; }

    uint64_t id() const { return id_; }
    uint64_t client_id() const { return client_id_; }
    uint32_t price() const { return price_; }
    const std::string& status() const { return status_; }

    std::strong_ordering operator<=>(const Order& other) const;
    bool operator==(const Order& other) const;
};
