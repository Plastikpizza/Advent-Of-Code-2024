#include<iostream>
#include<fstream>
#include<regex>
#include<vector>
#include<cmath>

using namespace std;

const int NUMOPS = 2;
enum Operations {Add, Mul};

vector<unsigned long> toBase(unsigned long n, unsigned long base) {
    vector<unsigned long> res;
    while(n > 0) {
        res.push_back(n % base);
        n /= base;
    }
    return res;
}

unsigned long getEl(vector<unsigned long>& vec, size_t n) {
    if (n >= vec.size()) return 0;
    return vec.at(n);
}

int main(int argc, char const *argv[])
{
    ifstream input(argv[1]);
    string line;
    regex term("(\\d+):( \\d+)+");
    smatch termMatch;
    unsigned long total_calibration_result = 0;
    unsigned long total_calibration_result_2 = 0;
    while(getline(input, line)) {
        // parsing
        vector<unsigned long> numbers;
        int i = line.find(':');
        numbers.push_back(strtoul(line.substr(0,i).c_str(), NULL, 0));
        i += 1;
        while(i < line.length()) {
            int end = line.find(' ', i+1);
            if (end == -1) end = line.length();
            string sub = line.substr(i+1, end-i);
            numbers.push_back(strtoul(line.substr(i, end-i).c_str(), NULL, 0));
            i = end;
        }
        // solving part 1
        {
            unsigned long possibilities = 1;
            for(int i = 2; i < numbers.size(); i++) possibilities *= NUMOPS;
            for (int per = 0; per < possibilities; per++) {
                
                auto ops = toBase(per, NUMOPS);
                auto val = numbers[1];

                for(int i = 2; i < numbers.size(); i++) {
                    if (getEl(ops, i-2) == 0) {
                        val += numbers[i];
                    } else if (getEl(ops, i-2) == 1) {
                        val *= numbers[i];
                    }
                }
                if (val == numbers[0]) {
                    total_calibration_result += val;
                    break;
                }
            }
        }
        // solving part 2
        {
            unsigned long possibilities = 1;
            for(int i = 2; i < numbers.size(); i++) possibilities *= (NUMOPS+1);
            for (int per = 0; per < possibilities; per++) {
                
                vector<unsigned long> ops = toBase(per, NUMOPS+1);
                unsigned long val = numbers[1];

                for(int i = 2; i < numbers.size(); i++) {
                    if (getEl(ops, i-2) == 0) {
                        val += numbers[i];
                    } else if (getEl(ops, i-2) == 1) {
                        val *= numbers[i];
                    } else if (getEl(ops, i-2) == 2) {
                        unsigned long mul = 1;
                        while(mul <= numbers[i]) {
                            mul *= 10;
                        }
                        val *= mul;
                        val += numbers[i];
                    }
                }
                if (val == numbers[0]) {
                    total_calibration_result_2 += val;
                    break;
                }
            }
        }
    }
    cout << "part 1: " << total_calibration_result << endl;
    cout << "part 2: " << total_calibration_result_2 << endl;
    return 0;
}
