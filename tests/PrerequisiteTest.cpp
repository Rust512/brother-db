#include <gtest/gtest.h>

TEST(PrerequisiteTest, VerifySizeOfStdByteIsOneByte) {
    EXPECT_EQ(CHAR_BIT, 8);
    EXPECT_EQ(std::numeric_limits<unsigned char>::digits, 8);
}
