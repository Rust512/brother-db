#include "Page.hpp"
#include <gtest/gtest.h>

TEST(DynamicBitSetTest, VerifySizeOfStdByteIsOneByte) {
    EXPECT_EQ(CHAR_BIT, 8);
    EXPECT_EQ(std::numeric_limits<unsigned char>::digits, 8);
}

TEST(DynamicBitSetTest, PageTriviallyCopyable) {
    EXPECT_TRUE(std::is_trivially_copyable_v<Page>);
}
