#include "DynamicBitSet.hpp"
#include <cassert>
#include <cstring>

std::size_t DynamicBitSet::getCapacity() const { return bitset.getSize() * 8; }

std::size_t DynamicBitSet::getSize() const { return size; }

bool DynamicBitSet::test(std::size_t index) const {
    assert(index < size && "index out of bounds");

    size_t pos = index / 8ULL;
    size_t bitPos = index % 8ULL;

    return (bitset[pos] >> bitPos) & 1;
}

void DynamicBitSet::set(std::size_t index) {
    assert(index < size && "index out of bounds");

    size_t pos = index / 8ULL;
    size_t bitPos = index % 8ULL;

    bitset[pos] |= (1U << bitPos);
}

void DynamicBitSet::clear(std::size_t index) {
    assert(index < size && "index out of bounds");

    size_t pos = index / 8ULL;
    size_t bitPos = index % 8ULL;

    bitset[pos] &= ~(1U << bitPos);
}

void DynamicBitSet::push_back(bool value) {
    // If the container is full, push another empty value in the container.
    if (getSize() == getCapacity()) {
        bitset.push_back(0U);
    }

    if (value == false) {
        return;
    }

    size_t index = size;
    set(index);
    size++;
}
