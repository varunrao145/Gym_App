#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <iostream>
#include <limits>
#include <string>
#include <cctype>

template <typename T>
void getValidInput(T& var) {
    while (!(std::cin >> var)) {
        std::cout << "Invalid input. Please enter a valid value: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

inline void getValidString(std::string& var) {
    while (true) {
        std::cin >> var;
        bool valid = true;
        for (char c : var) {
            if (!std::isalpha(c)) {
                valid = false;
                break;
            }
        }
        if (valid) {
            break;
        } else {
            std::cout << "Invalid input. Please enter alphabetic characters only: ";
        }
    }
}

#endif // INPUT_VALIDATOR_H
