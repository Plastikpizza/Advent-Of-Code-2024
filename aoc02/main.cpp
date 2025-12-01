#include<iostream>
#include<fstream>
#include<vector>
#include<memory>
#include<format>

enum ListMode {undefined, increasing, decreasing};
enum Judgement {safe, unsafe};

std::pair<Judgement, std::string> judgeReport(std::vector<int>& list) {
    if (list.size() < 2) return std::pair(unsafe, "too short");
    int prev = list[0];
    ListMode answer = undefined;
    for (int i = 1; i < list.size(); i++) {
        int cur = list[i];
        if (cur < prev) {
            if (answer == undefined) {
                answer = decreasing;
            } else if (answer == increasing) {
                return std::pair(unsafe, "decreased but should have increased");
            }
        } else if (cur > prev) {
            if (answer == undefined) {
                answer = increasing;
            } else if (answer == decreasing) {
                return std::pair(unsafe, "increased but should have decreased");
            }
        }
        if (abs(cur-prev) < 1 || abs(cur-prev) > 3) {
            return std::pair(unsafe, std::format("abs(cur-prev) is {}", abs(cur-prev)));
        }
        prev = cur;
    }
    return std::pair(safe, "reached end of function!");
}

std::pair<Judgement, std::string> judgeReport2(std::vector<int>& list) {
    if (list.size() < 2) return std::pair(unsafe, "too short");
    for (int skip = -1; skip < ((int) list.size()); skip++) {
        std::pair<Judgement,std::string> ret;
        ListMode pattern = undefined;
        int prev = list[skip == 0 ? 1 : 0];
        for (int i = (skip == 0 ? 2 : 1); i < list.size(); i++) {
            // std::cout << "skip: " << skip << " i: " << i << std::endl; 
            if (i == skip) {
                continue;
            }
            int cur = list[i];
            if (cur < prev) {
                if (pattern == undefined) {
                    pattern = decreasing;
                } else if (pattern == increasing) {
                    ret = std::pair(unsafe, "decreased but should have increased");
                }
            } else if (cur > prev) {
                if (pattern == undefined) {
                    pattern = increasing;
                } else if (pattern == decreasing) {
                    ret = std::pair(unsafe, "increased but should have decreased");
                }
            }
            if (abs(cur-prev) < 1 || abs(cur-prev) > 3) {
                ret = std::pair(unsafe, std::format("abs(cur-prev) is {}", abs(cur-prev)));
            }
            if (ret.first == unsafe) {
                break;
            }
            prev = cur;
        }
        if (ret.first == safe) return std::pair(safe, std::format("safe for skip={}", skip));
    }
    return std::pair(unsafe, "reached end of function!");
}

std::vector<int> parseLine(std::string& line) {
    std::vector<int> ans; 
    std::string buf;
    for (const char c : (line + " ")) {
        if(c != ' ') {
            buf += c;
        } else {
            ans.push_back(stoi(buf));
            buf = "";
        }
    }
    return std::vector<int>(ans);
}

int main(int argc, char const *argv[])
{
    std::ifstream input(argv[1]);
    std::string line;
    uint count = 0;
    uint count2 = 0;
    while(getline(input, line)) {
        auto report = parseLine(line);
        auto judgement = judgeReport(report);
        std::cout << line << " is " << (judgement.first == safe ? "save: " : "unsave: ") << judgement.second << std::endl;
        if (judgement.first == safe) {
            count += 1;
        }
        judgement = judgeReport2(report);
        if (judgement.first == safe) {
            count2 += 1;
        }
    }
    std::cout << "part 1: " << count << std::endl;
    std::cout << "part 2: " << count2 << std::endl;
    return 0;
}
