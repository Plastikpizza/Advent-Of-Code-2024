#include<map>
#include<set>
#include<vector>
#include<fstream>
#include<utility>
#include<iostream>
#include<optional>

using namespace std;

struct PlotState {
    char type;
    int regionId=-1;
};

struct Coord {
    int x, y;
    bool operator<(const Coord& other) const {
        // required for putting coords into sets
        return std::tie(x, y) < std::tie(other.x, other.y);
    }
};

Coord loc(int x, int y) {
    return Coord{x,y};
}

using region = std::set<Coord>;

region neighbors(Coord pos) {
    region result;
    auto x = pos.x;
    auto y = pos.y;
    result.insert(loc(x-1, y  ));
    result.insert(loc(x  , y-1));
    result.insert(loc(x+1, y  ));
    result.insert(loc(x  , y+1));
    return result;
}

bool exists(map<Coord, PlotState>& field, Coord pos) {
    return field.find(pos) != field.end();
}

string showCoord(Coord pos) {
    return string("(") + to_string(pos.x) + string(",") + to_string(pos.y) + string(")");
}

int outline_length(region reg) {
    int result = 0;
    for (Coord pos : reg) {
        int x, y;
        x = pos.x;
        y = pos.y;
        if (reg.find(loc(x-1, y)) == reg.end()) {
            result++;
        }
        if (reg.find(loc(x, y-1)) == reg.end()) {
            result++;
        }
        if (reg.find(loc(x+1, y)) == reg.end()) {
            result++;
        }
        if (reg.find(loc(x, y+1)) == reg.end()) {
            result++;
        }
    }
    return result;
}

int area(region reg) {
    return reg.size();
}

enum Direction {Up, Left, Right, Down};

Coord go(Coord pos, Direction dir) {
    if (dir == Left)  return loc(pos.x-1, pos.y);
    if (dir == Up)    return loc(pos.x, pos.y-1);
    if (dir == Right) return loc(pos.x+1, pos.y);
                      return loc(pos.x, pos.y+1);
}

Direction turnLeft(Direction going) {
    if (going == Up) return Left;
    if (going == Right) return Up;
    if (going == Down) return Right;
    return Down;
}

Direction turnRight(Direction going) {
    return turnLeft(turnLeft(turnLeft(going)));
}

string showDir(Direction dir) {
    if (dir == Left) return "Left";
    if (dir == Right) return "Right";
    if (dir == Up) return "Up";
    return "Down";
}

bool in(region& reg, Coord pos) {
    return (reg.find(pos) != reg.end());
}

bool cornerPointAtLowerRightOfCoord(region& reg, Coord pos) {
    bool a = in(reg, pos);
    bool b = in(reg, go(pos, Right));
    bool c = in(reg, go(pos, Down));
    bool d = in(reg, go(go(pos, Right), Down));
    return 
        ((!b)&&(!c)&&d) 
        || ((!a) && c && (!d)) 
        || ((!a) && b && (!d)) 
        || (a && (!b) && (!c)) 
        || ((!a) && b && c)
        || (b && c && (!d))
        || (a && (!b) && d)
        || (a && (!c) && d);
}

bool isSpecialCorner(region& reg, Coord pos) {
    bool a = in(reg, pos);
    bool b = in(reg, go(pos, Right));
    bool c = in(reg, go(pos, Down));
    bool d = in(reg, go(go(pos, Right), Down));
    return (a && d && (!b) && (!c)) || ((!a) && b && c && (!d));
}

int corners(region& reg) {
    // 1. double extend the regions borders and keep all coords:
    region helper;
    region superregion;
    for(Coord c : reg) {
        auto n = neighbors(c);
        helper.insert(n.begin(),n.end());
    }
    for(Coord c : helper) {
        auto n = neighbors(c);
        superregion.insert(n.begin(),n.end());
    }
    superregion.insert(reg.begin(),reg.end());
    superregion.insert(helper.begin(), helper.end());
    int corners = 0;
    for (Coord pos : superregion) {
        if (cornerPointAtLowerRightOfCoord(reg, pos)) {
            if (isSpecialCorner(reg, pos)) {
                corners += 2;
            } else {
                corners++;
            }
        }
    }
    return corners;
}

set<Coord> fillRegion(map<Coord, PlotState>& field, Coord start, int regionId) {
    set<Coord> result;
    if (exists(field, start)) {
        field.at(start).regionId = regionId;
        char fieldType = field.at(start).type;
        set<Coord> toCheck = neighbors(start);
        set<Coord> checked;
        checked.insert(start);
        result.insert(start);
        while (true) {
            if (toCheck.size() < 1) {
                break;
            } 
            Coord pos = *toCheck.begin();
            // cout << showCoord(pos) << " is being checked." << endl;
            if (exists(field, pos)) {
                if (field.at(pos).type == fieldType) {
                    field.at(pos).regionId = regionId;
                    result.insert(pos);
                    for(auto i : neighbors(pos)) {
                        if (checked.find(i)==checked.end()) {
                            toCheck.insert(i);
                        }
                    }
                }
            }
            checked.insert(pos);
            toCheck.erase(pos);
        }
    }
    return result;
}

int main(int argc, char const *argv[])
{
    ifstream input(argv[1]);
    string line;
    map<Coord, PlotState> field;
    set<Coord> open;
    int y = 0;
    while(getline(input, line)) {
        int x = 0;
        for(char c : line) {
            field[loc(x,y)] = PlotState{c, -1};
            open.insert(loc(x,y));
            x++;
        }
        y++;
    }
    int regionIdCounter = 0;
    vector<region> regions;
    while(open.size() > 0) {
        Coord pos = *open.begin();
        auto res = fillRegion(field, pos, regionIdCounter++);
        for (auto i :res) {
            open.erase(i);
        }
        open.erase(pos);
        regions.push_back(res);
    }
    int p1 = 0;
    int p2 = 0;
    for (region r : regions) {
        cout << "len: " << outline_length(r) << " area: " << area(r) 
        << " corners: " << corners(r) 
        << endl;
        p1 += outline_length(r) * area(r);
        p2 += corners(r) * area(r);
    }
    cout << "part 1: " << p1 << endl;
    cout << "part 2: " << p2 << endl;
    return 0;
}
