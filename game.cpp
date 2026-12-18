#include "game.hpp"

#include <algorithm>
#include <array>
#include <istream>
#include <ostream>
#include <random>

namespace {

bool isValidGuess(const std::string& guess)
{
    if (guess.size() != 4 || guess.front() == '0') {
        return false;
    }

    std::array<bool, 10> used{};
    for (char digit : guess) {
        if (digit < '0' || digit > '9' || used[digit - '0']) {
            return false;
        }
        used[digit - '0'] = true;
    }
    return true;
}

void printHint(const std::string& secret, const std::string& guess, std::ostream& output)
{
    int bulls = 0;
    int cows = 0;
    for (std::size_t position = 0; position < secret.size(); ++position) {
        if (guess[position] == secret[position]) {
            ++bulls;
        } else if (secret.find(guess[position]) != std::string::npos) {
            ++cows;
        }
    }

    constexpr const char* bullWords[] = {"быков", "бык", "быка", "быка"};
    constexpr const char* cowWords[] = {"коров", "корова", "коровы", "коровы", "коровы"};
    output << bulls << ' ' << bullWords[bulls] << " и " << cows << ' ' << cowWords[cows] << '\n';
}

}

std::string generateSecret()
{
    std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> firstDigit(1, 9);
    std::string digits = "0123456789";

    std::swap(digits[0], digits[firstDigit(generator)]);
    std::shuffle(digits.begin() + 1, digits.end(), generator);
    return digits.substr(0, 4);
}

void playGame(const std::string& secret, std::istream& input, std::ostream& output)
{
    output << "Быки и коровы\n"
           << "Компьютер загадал четырёхзначное число с различными цифрами.\n";

    std::string guess;
    while (true) {
        output << "Введите число: " << std::flush;
        if (!std::getline(input, guess)) {
            output << "\nВвод завершён.\n";
            return;
        }
        if (!isValidGuess(guess)) {
            output << "Введите четыре разные цифры. Первая цифра должна быть от 1 до 9.\n";
            continue;
        }
        if (guess == secret) {
            output << "4 быка\n";
            return;
        }
        printHint(secret, guess, output);
    }
}
