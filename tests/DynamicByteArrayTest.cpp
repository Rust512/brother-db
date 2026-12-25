#include "DynamicByteArray.hpp"
#include <cstdint>
#include <gtest/gtest.h>

TEST(
    DynamicByteArrayTest,
    OnNonDefaultConstructor_IfSizeIsPowerOfTwo_CapacityShouldBeSameAsSizeAndAllValuesZero) {
    uint32_t size = 1U << 3;
    DynamicByteArray array(size);
    EXPECT_EQ(array.getCapacity(), size);

    for (auto i = static_cast<uint32_t>(0); i < size; i++) {
        EXPECT_EQ(array[i], static_cast<uint32_t>(0));
    }
}

TEST(
    DynamicByteArrayTest,
    OnNonDefaultConstructor_IfSizeIsNotAPowerOfTwo_CapacityShouldBeTheNextPowerOfTwo) {
    uint32_t size = 20U;
    uint32_t expectedCapacity = 32U;
    DynamicByteArray array(size);
    EXPECT_EQ(array.getCapacity(), expectedCapacity);

    for (auto i = static_cast<uint32_t>(0); i < size; i++) {
        EXPECT_EQ(array[i], static_cast<uint32_t>(0));
    }
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeAndCapacityAreZero_SizeIncrementsAndCapacityIsFour) {
    DynamicByteArray array;
    array.push_back(3U);

    EXPECT_EQ(array.getSize(), 1U);
    EXPECT_EQ(array.getCapacity(), 4U);
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeLessThanCapacity_SizeIncrementsAndCapacityIsUnchanged) {
    uint32_t size = 20U;
    DynamicByteArray array(size);

    array.push_back(3U);

    EXPECT_EQ(array.getSize(), size + 1U);
    EXPECT_EQ(array.getCapacity(), 32U);
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeEqualToCapacity_SizeIncrementsAndCapacityIsDoubled) {
    uint32_t size = 16U;
    DynamicByteArray array(size);

    EXPECT_EQ(array.getCapacity(), size);

    array.push_back(3U);

    EXPECT_EQ(array.getSize(), size + 1U);
    EXPECT_EQ(array.getCapacity(), 2U * size);
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeIsMaximum_SizeAndCapacityShouldBeSameAsMaximumCapacity) {
    uint32_t size = DynamicByteArray::CAPACITY_LIMIT;
    DynamicByteArray array(size);

    EXPECT_EQ(DynamicByteArray::CAPACITY_LIMIT, array.getCapacity());

    array.push_back(3U);

    EXPECT_EQ(array.getSize(), size);
    EXPECT_EQ(array.getCapacity(), DynamicByteArray::CAPACITY_LIMIT);
}
