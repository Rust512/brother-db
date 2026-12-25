#pragma once

#include "DynamicByteArray.hpp"

class DynamicBitSet {
  private:
    std::size_t size = 0;
    DynamicByteArray bitset;

  public:
    DynamicBitSet() = default;
    DynamicBitSet(std::size_t);
    DynamicBitSet(const DynamicByteArray &);

    std::size_t getCapacity() const;
    const DynamicByteArray &getContent() const;
    std::size_t getSize() const;
    bool test(std::size_t) const;
    void set(std::size_t);
    void clear(std::size_t);
    void push_back(bool);
};
