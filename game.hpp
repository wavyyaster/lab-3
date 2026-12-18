#ifndef LAB3_GAME_HPP
#define LAB3_GAME_HPP

#include <iosfwd>
#include <string>

std::string generateSecret();
void playGame(const std::string& secret, std::istream& input, std::ostream& output);

#endif
