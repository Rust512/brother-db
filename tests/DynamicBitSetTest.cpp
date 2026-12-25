#include "DynamicBitSet.hpp"
#include "DynamicByteArray.hpp"
#include <cstdint>
#include <gtest/gtest.h>

TEST(DynamicBitSetTest,
     constructor_IfRequestedSizeIsOne_BitSetAndArraySizeIsOne) {
    DynamicBitSet bitSet(1);
    EXPECT_EQ(bitSet.getSize(), 1);
    EXPECT_EQ(bitSet.test(0), false);
}

TEST(DynamicBitSetTest,
     test_IfFirstEntryFourthBitIsSet_ShouldReturnTrueOnIndex3) {
    DynamicByteArray byteArray;
    byteArray.push_back(static_cast<uint8_t>(4U));

    DynamicBitSet bitSet(byteArray);
    EXPECT_EQ(bitSet.test(3), true);
}

TEST(DynamicBitSetTest,
     test_IfFirstEntryFourthBitIsSet_ShouldReturnFalseOnIndex2) {
    DynamicByteArray byteArray;
    byteArray.push_back(static_cast<uint8_t>(4U));

    DynamicBitSet bitSet(byteArray);
    EXPECT_EQ(bitSet.test(3), false);
}

TEST(DynamicBitSetTest, set_IfFourthBitIsUnSet_ShouldSetBitOnIndex3AfterSet) {
    DynamicBitSet bitSet(1);

    EXPECT_EQ(bitSet.test(3), false);

    bitSet.set(3);

    EXPECT_EQ(bitSet.test(3), true);
}

TEST(DynamicBitSetTest,
     clear_IfFourthBitIsSet_ShouldClearBitOnIndex3AfterClear) {
    DynamicByteArray byteArray;
    byteArray.push_back(static_cast<uint8_t>(4U));

    DynamicBitSet bitSet(byteArray);

    EXPECT_EQ(bitSet.test(3), true);

    bitSet.clear(3);

    EXPECT_EQ(bitSet.test(3), true);
}

TEST(DynamicBitSetTest, push_back_IfSizeLessThanCapacity_ShouldIncreaseSize) {
    size_t size = 2;
    DynamicBitSet bitSet(size);
    size_t capacity = bitSet.getCapacity();

    EXPECT_EQ(bitSet.getSize(), size);
    EXPECT_EQ(bitSet.getCapacity(), capacity);

    bitSet.push_back(true);

    EXPECT_EQ(bitSet.getSize(), size + 1);
    EXPECT_EQ(bitSet.getCapacity(), capacity);
    EXPECT_EQ(bitSet.test(size), true);
}

TEST(DynamicBitSetTest, push_back_IfSizeEqualToCapacity_ShouldIncreaseSizeAndCapacity) {
    size_t size = 8;
    DynamicBitSet bitSet(size);
    size_t capacity = bitSet.getCapacity();

    EXPECT_EQ(bitSet.getSize(), size);
    EXPECT_EQ(bitSet.getCapacity(), capacity);

    bitSet.push_back(true);

    EXPECT_EQ(bitSet.getSize(), size + 1);
    EXPECT_GT(bitSet.getCapacity(), capacity);
    EXPECT_EQ(bitSet.test(size), true);
}
