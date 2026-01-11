//
// Created by Yuri Moiseyenko on 2025-12-28.
//
#include "random_generator.h"
#include <iostream>
#include <random>

const char* generateRandomString(int length, bool useUpper, bool useLower, bool useDigits, bool useSpecial) {
    const char* upperCase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char* lowerCase = "abcdefghijklmnopqrstuvwxyz";
    const char* numbers = "0123456789";
    const char* special = "!@#$%^&*()_+-=[]{}|;:,.<>?";

    // We need to build the character set dynamically, so we'll use a static buffer
    static char allChars[100]; // Assuming maximum 99 characters + null terminator
    int allCharsIndex = 0;

    if (useUpper) {
        for (int i = 0; upperCase[i] != '\0'; i++) {
            allChars[allCharsIndex++] = upperCase[i];
        }
    }
    if (useLower) {
        for (int i = 0; lowerCase[i] != '\0'; i++) {
            allChars[allCharsIndex++] = lowerCase[i];
        }
    }
    if (useDigits) {
        for (int i = 0; numbers[i] != '\0'; i++) {
            allChars[allCharsIndex++] = numbers[i];
        }
    }
    if (useSpecial) {
        for (int i = 0; special[i] != '\0'; i++) {
            allChars[allCharsIndex++] = special[i];
        }
    }

    allChars[allCharsIndex] = '\0'; // Null terminate

    if (allChars[0] == '\0') {
        std::cerr << "Error: At least one character type must be selected." << std::endl;
        return "";
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, allCharsIndex - 1);

    // Return a static buffer - this is a limitation of using const char*
    static char result[1000]; // Assuming maximum 999 characters + null terminator
    for (int i = 0; i < length; i++) {
        result[i] = allChars[dist(gen)];
    }
    result[length] = '\0'; // Null terminate

    return result;
}