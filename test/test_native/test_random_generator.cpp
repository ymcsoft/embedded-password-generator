//
// Created by Yuri Moiseyenko on 2026-01-08.
//
#include "../../include/random_generator.h"
#include "../../src/random_generator.cpp"
#include <gtest/gtest.h>
#include <string>

TEST(RandomGeneratorTest, GenerateLength) {
    const char* str = generateRandomString(10, true, true, true, true);
    EXPECT_EQ(strlen(str), 10);
}

TEST(RandomGeneratorTest, GenerateUppercaseOnly) {
    const char* str = generateRandomString(20, true, false, false, false);
    for (int i = 0; i < 20; i++) {
        EXPECT_TRUE(str[i] >= 'A' && str[i] <= 'Z');
    }
}

TEST(RandomGeneratorTest, GenerateLowercaseOnly) {
    const char* str = generateRandomString(15, false, true, false, false);
    for (int i = 0; i < 15; i++) {
        EXPECT_TRUE(str[i] >= 'a' && str[i] <= 'z');
    }
}

TEST(RandomGeneratorTest, GenerateDigitsOnly) {
    const char* str = generateRandomString(12, false, false, true, false);
    for (int i = 0; i < 12; i++) {
        EXPECT_TRUE(str[i] >= '0' && str[i] <= '9');
    }
}

TEST(RandomGeneratorTest, GenerateSpecialOnly) {
    const char* specialChars = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    const char* str = generateRandomString(8, false, false, false, true);
    for (int i = 0; i < 8; i++) {
        EXPECT_NE(std::string(specialChars).find(str[i]), std::string::npos);
    }
}
TEST(RandomGeneratorTest, GenerateAllTypes) {
    const char* str = generateRandomString(30, true, true, true, true);
    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
    const char* specialChars = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    for (int i = 0; i < 30; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') hasUpper = true;
        else if (str[i] >= 'a' && str[i] <= 'z') hasLower = true;
        else if (str[i] >= '0' && str[i] <= '9') hasDigit = true;
        else if (std::string(specialChars).find(str[i]) != std::string::npos) hasSpecial = true;
    }
    EXPECT_TRUE(hasUpper);
    EXPECT_TRUE(hasLower);
    EXPECT_TRUE(hasDigit);
    EXPECT_TRUE(hasSpecial);
}

TEST(RandomGeneratorTest, NoCharacterTypesSelected) {
    const char* str = generateRandomString(10, false, false, false, false);
    EXPECT_STREQ(str, "");
}