#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<bits/stdc++.h>

std::pair<int, int> parseLine(const std::string& line) {
    std::size_t len = line.length();
    std::size_t endIndex = len+1;
    std::size_t startIndex = len+1;
    for (int i=0; i<line.length(); i++) {
        const char c = line[i];
        if (c == ' ') {
            endIndex = i;
        } else if (startIndex >= len && endIndex < len) {
            startIndex = i;
        }
    }
    int e1 = stoi(line.substr(0, endIndex));
    int e2 = stoi(line.substr(startIndex, len));
    return std::pair{e1, e2};
}

int main() {
    std::ifstream input("input.txt");
    std::string line;
    std::vector<int> l1;
    std::vector<int> l2;
    while (getline(input, line)) {
        // std::cout << "Line is: " << line << std::endl;
        std::pair res = parseLine(line);
        l1.push_back(res.first);
        l2.push_back(res.second);
    }
    std::sort(l1.begin(), l1.end(), [](int a,int b){return a<b;});
    std::sort(l2.begin(), l2.end(), [](int a,int b){return a<b;});
    int sum = 0;
    for (int i = 0; i < l1.size(); i++) {
        sum += abs(l1[i]-l2[i]);
    }
    std::cout << "part 1: " << sum << std::endl;

    std::map<int, int> freq;
    bool done{false};
    int start = 0;
    int end = 1;
    while (true) {
        if (l2[end] != l2[start]) {
            freq[l2[start]] = end - start;
            start = end;
        }
        end++;
        if (end >= l2.size()) break;
    }

    sum = 0;
    // for (auto a : freq) {
    //     // std::couft << a.first << ": " << a.second << std::endl;;
    //     // sum += a.first * a.second;
    // }
    for (const int a : l1) {
        sum += a * freq[a];
    }
    std::cout << "part 2: " <<  sum << std::endl;
    // std::cout << "freq[123]: " << freq[123] << std::endl;
}