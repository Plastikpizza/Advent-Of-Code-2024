#include<iostream>
#include<fstream>
#include <vector>
#include <regex>

int main(int argc, char** argv) {
    std::ifstream input(argv[1]);
    std::string line;
    std::regex mutOperation("mul\\((\\d+),(\\d+)\\)");
    std::regex operations2("mul\\((\\d+),(\\d+)\\)|do\\(\\)|don't\\(\\)");

    long sum = 0;
    long sum2 = 0;
    bool active = true;

    while(getline(input, line)) {
        {
            auto iterBegin = std::sregex_iterator(line.begin(), line.end(), mutOperation);
            auto iterEnd = std::sregex_iterator();
            std::cout << "line: " << line << std::endl;
            for (std::sregex_iterator i = iterBegin; i != iterEnd; ++i) {
                std::smatch match = *i;
                std::string matchStr = match.str();
                std::cout << "found: " << matchStr << std::endl;
                sum += (stoi(match[1].str()) * stoi(match[2].str()));
            }
        }
        // part 2
        {
            auto iterBegin = std::sregex_iterator(line.begin(), line.end(), operations2);
            auto iterEnd = std::sregex_iterator();
            for (std::sregex_iterator i = iterBegin; i != iterEnd; ++i) {
                std::smatch match = *i;
                std::string matchStr = match.str();
                if (matchStr == "do()") {
                    active = true;
                } else if (matchStr == "don't()") {
                    active = false;
                } else if (active) {
                    sum2 += (stoi(match[1].str()) * stoi(match[2].str()));
                }
                std::cout << "found: " << matchStr << std::endl;
            }
        }
    }
    std::cout << "part 1: " << sum << std::endl;
    std::cout << "part 2: " << sum2 << std::endl;
    return 0;
}