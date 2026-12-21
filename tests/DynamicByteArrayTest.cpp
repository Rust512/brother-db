#include "DynamicByteArray.hpp"
#include <cstdint>
#include <gtest/gtest.h>

TEST(DynamicByteArrayTest,
     OnNonDefaultConstructor_IfSizeIsPowerOfTwo_CapacityShouldBeSameAsSize) {
    uint16_t size = 1 << 3;
    DynamicByteArray array(size);
    EXPECT_EQ(array.getCapacity(), size);
}

TEST(
    DynamicByteArrayTest,
    OnNonDefaultConstructor_IfSizeIsNotAPowerOfTwo_CapacityShouldBeTheNextPowerOfTwo) {
    uint16_t size = 20;
    uint16_t expectedCapacity = 32;
    DynamicByteArray array(size);
    EXPECT_EQ(array.getCapacity(), expectedCapacity);
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeAndCapacityAreZero_SizeIncrementsAndCapacityIsFour) {
    DynamicByteArray array;
    array.push_back(3u);

    EXPECT_EQ(array.getSize(), 1);
    EXPECT_EQ(array.getCapacity(), 4);
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeLessThanCapacity_SizeIncrementsAndCapacityIsUnchanged) {
    uint16_t size = 20;
    DynamicByteArray array(size);

    array.push_back(3u);

    EXPECT_EQ(array.getSize(), size + 1);
    EXPECT_EQ(array.getCapacity(), 32);
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeEqualToCapacity_SizeIncrementsAndCapacityIsDoubled) {
    uint16_t size = 16;
    DynamicByteArray array(size);

    EXPECT_EQ(array.getCapacity(), size);

    array.push_back(3u);

    EXPECT_EQ(array.getSize(), size + 1);
    EXPECT_EQ(array.getCapacity(), 2 * size);
}

TEST(DynamicByteArrayTest,
     PushBack_WhenSizeIsMaximum_SizeAndCapacityShouldBeSameAsMaximumCapacity) {
    uint32_t size = DynamicByteArray::CAPACITY_LIMIT;
    DynamicByteArray array(size);

    EXPECT_EQ(DynamicByteArray::CAPACITY_LIMIT, array.getCapacity());

    array.push_back(3u);

    EXPECT_EQ(array.getSize(), size);
    EXPECT_EQ(array.getCapacity(), DynamicByteArray::CAPACITY_LIMIT);
}
