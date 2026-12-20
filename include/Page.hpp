#pragma once

#include "DynamicBitSet.hpp"
#include "Serializable.hpp"
#include <cstddef>
#include <cstdint>
#include <span>

constexpr unsigned long long int MAX_PAGE_SIZE = 4096;

class PageHeader {
  private:
    // uint16_t is the smallest type that can fit MAX_PAGE_SIZE.
    uint16_t recordSize = 1;
    uint16_t recordCount = 0;
    DynamicBitSet slotFree;

  public:
    PageHeader() = default;
    
    template <Serializable T>
    void setRecordSize(const T&);
};

class Page {
  private:
    std::size_t length = 0;
    std::array<std::byte, MAX_PAGE_SIZE> buffer;
    std::span<std::byte, MAX_PAGE_SIZE> rawData{buffer};

  public:
    Page() = default;
    std::size_t getLength() const;
};
