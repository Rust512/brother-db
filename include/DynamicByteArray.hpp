#pragma once

#include <cstdint>

class DynamicByteArray {
  private:
    uint8_t *data = nullptr;
    uint16_t size = 0;
    uint16_t capacity = 0;

  public:
    DynamicByteArray() = default;
    ~DynamicByteArray();
    DynamicByteArray(std::size_t);
    uint8_t &operator[](std::size_t) noexcept;
    const uint8_t &operator[](std::size_t) const noexcept;
    void push_back(uint8_t);
    std::size_t getSize() const noexcept;
    std::size_t getCapacity() const noexcept;
    std::size_t memorySize() const noexcept;
};
