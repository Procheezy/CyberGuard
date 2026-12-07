// CyberGuard | CPSC 362 | Student: Dylan Prochazka
// Prevent this header from being included more than once in the same source file.
#pragma once
// Store the results of a password analysis.
struct Analysis {
    // Store the password length and its estimated score from 0 to 100.
    int length, score;
    // Track the character groups, common passwords, patterns, and whether the input is valid.
    bool upper, lower, digit, symbol, common, pattern, valid;
    // Return the text version of the strength score.
    const char* rating() const;
};
// Group the password analysis logic into its own class.
class PasswordAnalyzer {
public:
    // Analyze a sample without needing to create a PasswordAnalyzer object.
    static Analysis analyze(const char* sample);
};
// Store the requested length and which character groups to use.
struct Settings { int length; bool upper, lower, digit, symbol; };
// Define the type of function that supplies random bytes and reports success.
using RandomBytes = bool (*)(unsigned char*, unsigned int);
// Group the password generation logic into its own class.
class PasswordGenerator {
public:
    // Output must have room for 65 bytes. Clears output on failure.
    // Generate a password using the supplied settings and random-byte function.
    static bool generate(const Settings& settings, char* output, RandomBytes random);
};
