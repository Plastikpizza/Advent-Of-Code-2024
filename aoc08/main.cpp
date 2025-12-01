#include<iostream>
#include<fstream>
#include<assert.h>
#include<vector>
#include<map>
#include<set>
#include<format>

using namespace std;

string show(pair<int, int> coord) {
    return string("(") + to_string(coord.first) + "," + to_string(coord.second) + ")";
}

pair<int, int> mirror(pair<int, int> p1, pair<int, int> p2) {
    int dx = p2.first - p1.first;
    int dy = p2.second - p1.second;
    return make_pair(p1.first - dx, p1.second - dy);
}

pair<int, int> delta(pair<int, int> p1, pair<int, int> p2) {
    int dx = p2.first - p1.first;
    int dy = p2.second - p1.second;
    return make_pair(dx, dy);
}

pair<int, int> vecAdd(pair<int, int> p1, pair<int, int> p2) {
    return make_pair(p1.first + p2.first, p1.second + p2.second);
}

bool inField(pair<int, int> p1, int fieldSize) {
    return p1.first >= 0 && p1.second >= 0 && p1.first < fieldSize && p1.second < fieldSize;
}

void enterHarmonics(char freq, pair<int, int> c1, pair<int, int> c2, map<pair<int,int>, set<char>>& antinodes, int fieldSize) {
    auto d = delta(c1, c2);
    auto pos = vecAdd(c1, d);
    while(inField(pos, fieldSize)) {
        antinodes[pos].insert(freq);
        pos = vecAdd(pos, d);
    }
}

int main(int argc, char const *argv[])
{
    assert(argc > 1);
    // variables
    string line;
    map<pair<int,int>, char> field;
    map<char, set<pair<int,int>>> antennas;
    map<pair<int,int>, set<char>> antinodes;
    map<pair<int,int>, set<char>> antinodes2;
    // parsing
    fstream input(argv[1]);
    int y = 0;
    int x = 0;
    while(getline(input, line)) {
        x = 0;
        for(char c: line) {
            auto coord = make_pair(x, y);
            field[coord] = c;
            if (c != '.') {
                antennas[c].insert(coord);
            }
            x++;
        }
        y++;
    }
    {
        for(auto pair : antennas) {
            cout << pair.first << ": " << endl;
            for (auto coordA : pair.second) {
                for (auto coordB : pair.second) {
                    if (coordA != coordB) {
                        auto m = mirror(coordA, coordB);
                        antinodes[m].insert(pair.first);
                        enterHarmonics(pair.first, coordA, coordB, antinodes2, x);
                        cout << show(coordA) << " | " << show(coordB) << " = " << show(m) << endl;
                    }
                }
            }
            cout << endl;
        }
        cout << "field dims are (" << line.length() << "," << y << ")" << endl;
    }
    int part1 = 0;
    for (auto i : antinodes) {
        cout << show(i.first) << ": ";
        for (auto c : i.second) {
            cout << c << ", ";
        }
        if (i.first.first >= 0 && i.first.first < x && i.first.second >= 0 && i.first.second < y) {
            part1++;
        }
        cout << endl;
    }
    for(int i = 0; i < y; i++) {
        for(int j=0; j < x; j++) {
            auto coord = make_pair(j, i);
            if (antinodes.find(coord)!=antinodes.end()) {
                cout << "#";
            } else {
                cout << field[coord];
            }
        }
        cout << endl;
    }
    cout << "part 1: " << part1 << endl;
    int part2 = 0;
    for(int i = 0; i < y; i++) {
        for(int j=0; j < x; j++) {
            auto coord = make_pair(j, i);
            if (antinodes2.find(coord)!=antinodes2.end()) {
                cout << "#";
                part2++;
            } else {
                cout << field[coord];
            }
        }
        cout << endl;
    }
    cout << "part 2: " << part2 << endl;
    return 0;
}
