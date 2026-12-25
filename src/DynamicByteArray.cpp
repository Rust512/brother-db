#include "DynamicByteArray.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>

DynamicByteArray::DynamicByteArray(std::size_t size) {
    assert(size > 0 && "size should be non-zero");
    assert(size <= DynamicByteArray::CAPACITY_LIMIT && "size exceeds 65536");

    capacity = 1;
    while (capacity < size) {
        capacity *= 2;
    }

    data = new uint8_t[capacity];

    for (size_t i = 0; i < capacity; i++) {
        data[i] = static_cast<uint8_t>(0);
    }

    this->size = size;
}

DynamicByteArray::~DynamicByteArray() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

uint8_t &DynamicByteArray::operator[](size_t index) noexcept {
    assert(index < size && "index out of bounds");
    return data[index];
}

const uint8_t &DynamicByteArray::operator[](size_t index) const noexcept {
    assert(index < size && "index out of bounds");
    return data[index];
}

void DynamicByteArray::push_back(uint8_t value) {
    if (size < capacity) {
        data[size] = value;
        size++;
        return;
    }

    if (size == DynamicByteArray::CAPACITY_LIMIT) {
        std::cerr << "Byte Array size cannot be increased further\n";
        return;
    }

    uint32_t newCapacity =
        capacity == 0 ? 4
                      : std::min<uint32_t>(DynamicByteArray::CAPACITY_LIMIT,
                                           2u * capacity);
    uint8_t *newData = new uint8_t[newCapacity];
    if (size > 0) {
        std::memcpy(newData, data, size);
    }

    delete[] data;
    data = newData;

    data[size] = value;
    size++;
    capacity = newCapacity;
}

size_t DynamicByteArray::memorySize() const noexcept {
    // size of the data pointer depends on the CPU architecture.
    return sizeof(data) + sizeof(size) + sizeof(capacity);
}

size_t DynamicByteArray::getSize() const noexcept { return size; }

std::size_t DynamicByteArray::getCapacity() const noexcept { return capacity; }
