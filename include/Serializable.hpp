#pragma once

#include <concepts>
#include <cstddef>
#include <span>

template <typename T>
concept Serializable = std::is_trivially_copyable_v<T> &&
                       requires(const T &obj, std::span<std::byte> buffer) {
                           {
                               obj.serialize(buffer)
                           } -> std::same_as<std::size_t>;
                           { obj.deserialize() } -> std::same_as<void>;
                           { obj.memorySize() } -> std::convertible_to<std::size_t>;
                       };
