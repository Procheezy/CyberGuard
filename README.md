# CYBERGUARD 1.0 – PASSWORD SECURITY ANALYZER

**Student:** Dylan Prochazka  
**Course:** CPSC 362-08 – Foundations of Software Engineering  
**University:** California State University, Fullerton  
**Professor:** Mehdi Peiravi  
**Semester:** Fall 2026

## 1. PROJECT DESCRIPTION

CyberGuard is a desktop application written in C++ that helps users learn about password security. Users can check the strength of sample passwords, generate random passwords, and read cybersecurity tips.

The application runs directly on the user's computer without requiring an internet connection. It does not save passwords to files or send them over the internet.

## 2. APPLICATION FEATURES

- Analyze the strength of sample passwords.
- Display a password security score from 0 to 100.
- Detect common passwords and predictable patterns.
- Provide recommendations for improving password security.
- Generate random passwords between 16 and 64 characters.
- Customize the types of characters used in generated passwords.
- Copy generated passwords to the clipboard.
- Display helpful cybersecurity tips.
- Provide a simple graphical user interface.

## 3. SYSTEM REQUIREMENTS

To run the application:

- Windows 10 or Windows 11 (64-bit).

To compile and edit the source code:

- Visual Studio Code (recommended).
- Microsoft C/C++ extension for VS Code (recommended).
- Visual Studio Build Tools.
- Desktop development with C++.
- Windows SDK.

The application was developed using C++17 and successfully compiled on Windows using Microsoft Visual C++ version 19.52.37029.

## 4. HOW TO RUN THE APPLICATION

1. Extract the CyberGuard project ZIP file.
2. Open the CyberGuard folder.
3. Double-click CyberGuard.exe.
4. Select the feature you want to use.

**Analyzer:** Enter a fictional password and click Analyze to view its strength score and recommendations.

**Generator:** Enter a password length between 16 and 64 characters, select the desired character types, and click Generate.

**Security Tips:** View helpful information about password security.

**About:** View information about the application and its developer.

Click the X in the upper-right corner to close the application.

The executable is unsigned. If Windows displays a security warning, review and compile the provided source code rather than bypassing the warning.

## 5. HOW TO COMPILE THE SOURCE CODE

1. Extract Source_Code.zip.
2. Install Visual Studio Build Tools with Desktop development with C++ and the Windows SDK.
3. Open the x64 Native Tools Command Prompt from the Windows Start menu.
4. Navigate to the Source_Code folder.
5. Run the following command:

    build_windows.bat

6. After the compilation finishes, launch the application using:

    build\CyberGuard.exe

7. To run the automated test cases, enter:

    test_windows.bat

### Running Through Visual Studio Code

From the x64 Native Tools Command Prompt, navigate to the Source_Code folder. Close any existing VS Code windows and enter:

    code .

Once Visual Studio Code opens, use the following commands in its PowerShell terminal:

Compile the application:

    .\build_windows.bat

Run the application:

    .\build\CyberGuard.exe

Run the automated tests:

    .\test_windows.bat

### Alternative Linux Compilation

The Windows executable can also be built on Linux using Clang and LLD:

    bash tools/build_cross.sh

The automated core tests can be compiled and run on Linux using:

    g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic src/Security.cpp tests/TestCases.cpp -o core_tests

    ./core_tests

## 6. SOURCE CODE FILES

**main.cpp**

Controls the graphical interface, buttons, navigation, user input, and displayed results.

**Security.cpp**

Contains the code for analyzing passwords, calculating strength scores, detecting patterns, and generating random passwords.

**Security.h**

Defines the classes, structures, and functions used by Security.cpp.

**WinApi.h**

Provides access to Windows system functions used by the application.

**TestCases.cpp**

Contains 17 automated tests that check whether the main password security features work correctly.

**build_windows.bat**

Compiles the source code and creates CyberGuard.exe inside the build folder.

**test_windows.bat**

Compiles and runs the automated tests and displays the results.

All five C++ source and header files contain comments that explain important sections of the code.

## 7. SOFTWARE DESIGN

CyberGuard was designed using software engineering concepts learned throughout CPSC 362.

The application uses modularity and separation of concerns by dividing the program into smaller components. Each component has a specific responsibility, making the application easier to understand, maintain, and test.

The password analyzer checks password length, character types, common passwords, and predictable patterns.

The password generator uses a Windows security function called BCryptGenRandom to generate secure random numbers. It also ensures that the generated password contains characters from every selected character group.

The application was developed in smaller stages, including planning, designing, programming, testing, and making improvements.

## 8. SOFTWARE TESTING

CyberGuard was tested using automated and manual testing methods.

### Automated Testing

The 17 automated tests check password strength, password generation, invalid input, and error handling.

All 17 automated tests passed on both Linux and Windows.

One automated test also checked 100 randomly generated passwords to verify that they contained the correct length and character types.

### Manual Testing

Six manual tests were completed on the original Windows executable:

- TC-18: Application navigation — PASS
- TC-19: Password analyzer — PASS
- TC-20: Password generator — PASS
- TC-21: Clipboard functionality — PASS
- TC-22: Offline functionality and privacy — PASS
- TC-23: Application performance — PASS

### Final Test Results

| Testing Category | Passed | Failed |
|---|---:|---:|
| Automated Tests | 17 | 0 |
| Manual Tests | 6 | 0 |
| Total | 23 | 0 |

**Recorded Pass Rate: 100%**

On December 6, 2026, the application was successfully compiled and launched directly on Windows using Microsoft Visual C++. All 17 automated tests also passed on Windows after recompilation.

Screenshots were captured showing the working application and successful Windows test results.

Additional testing information can be found in:

- Documents/TestResults.txt
- Documents/Test_Cases.pdf
- Documents/Screenshots

The six manual tests were performed on the original executable. The newly compiled version was verified through automated testing and a successful application launch.

Exact performance measurements were not recorded.

## 9. KNOWN LIMITATIONS

- Password strength scores are estimates and do not guarantee security.
- The application only supports standard ASCII characters.
- The analyzer uses a limited list of common passwords and patterns.
- The application does not check databases for stolen or leaked passwords.
- Passwords generated using fewer character types may be weaker.
- The application does not permanently store or manage passwords.
- Clearing a password does not remove it from Windows clipboard history or guarantee its removal from system memory.

CyberGuard is designed for educational purposes. Users should only enter fictional sample passwords when testing the application. A trusted password manager should be used for real accounts.

## 10. PROJECT REFERENCES

The following course materials were used to guide the development of CyberGuard:

- Software Engineering: A Practitioner's Approach, 9th Edition, by Roger S. Pressman and Bruce R. Maxim.
- CPSC 362 lecture slides, Chapters 1–12.
- CPSC 362 course syllabus.
- Final project requirements document.
- Banking application diagram examples.
- Pong application diagram examples.
- Super Recorder presentation example.

These materials helped guide the project's planning, requirements, software diagrams, architecture, development, and testing.

The application uses standard Windows system functions and does not require additional third-party runtime libraries. No source code or artwork was copied from the example projects.
