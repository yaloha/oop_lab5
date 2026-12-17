#include "order.h"

std::strong_ordering Order::operator<=>(const Order& other) const {
    if (this->price() > other.price()) return std::strong_ordering::greater;
    else if (this->price() < other.price()) return std::strong_ordering::less;
    else {
        if (this->id() > other.id()) return std::strong_ordering::greater;
        else if (this->id() < other.id()) return std::strong_ordering::less;
        else return std::strong_ordering::equal;
    }
}

bool Order::operator==(const Order &other) const {
    return this->id() == other.id();
}
