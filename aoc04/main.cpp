#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<optional>

std::optional<char> at(std::vector<std::string>& field, int x, int y) {
    try {
        return field.at(y).at(x);
    } catch(...) {
        return std::nullopt;
    }
}

int main(int argc, char const *argv[])
{
    std::ifstream input(argv[1]);
    std::string line;
    std::vector<std::string> field;
    while(getline(input, line)) {
        field.push_back(line);
    }
    for (std::string line : field) {
        // std::cout << line << std::endl;
    }
    // std::cout << "field at (3,3): " << *at(field, 3, 3) << std::endl;

    uint p1Finds = 0;
    uint p2Finds = 0;
    for (int y = 0; y < field.size(); y++) {
        for (int x = 0; x < field.at(y).size(); x++) {
            // part 1
            for(int dx = -1; dx < 2; dx++) {
                for(int dy = -1; dy < 2; dy++) {
                    std::string reads;
                    for(int i = 0; i < 4; i++) {
                        reads += at(field, x+dx*i, y+dy*i).value_or(' ');
                    }
                    if(reads == "XMAS") {
                        p1Finds++;
                    }
                }
            }
            // std::cout << "y: " << y << " x: " << x << " char: " << at(field, x, y).value_or(' ') << std::endl; 
            // part 2
            if (at(field, x, y).value_or(' ') == 'A') {
                int masFound = 0;
                for (int dy = -1; dy < 2; dy += 2) {
                    for (int dx = -1; dx < 2; dx += 2) {
                        std::string reads;
                        for (int i = -1; i < 2; i++) {
                            reads += at(field, x+i*dx, y+i*dy).value_or(' ');
                        }
                        if (reads == "MAS") {
                            masFound++;
                        }
                    }
                }
                if (masFound > 1) {
                    p2Finds++;
                    // std::cout << "found X-MAS in line " << y << ":" << x << std::endl;
                }
            }
        }
    }
    std::cout << "part 1: " << p1Finds << std::endl;
    std::cout << "part 2: " << p2Finds << std::endl;
    return 0;
}
