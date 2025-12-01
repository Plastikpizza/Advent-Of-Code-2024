#include<iostream>
#include<fstream>
#include<vector>
#include<optional>
#include<format>
#include<map>
#include<thread>
#include<set>

using namespace std;

enum Direction {NORTH, WEST, SOUTH, EAST};

char lookup(vector<string>& field, int x, int y) {
    return field.at(y).at(x);
}

class Guard {
    public:
    int x;
    int y;
    Direction dir;
    Guard(int x, int y) : x(x), y(y) {
        dir = Direction::NORTH;
    }
    bool step(vector<string> field, optional<pair<int,int>> blockage = nullopt) {
        int checkX, checkY;
        if (dir == NORTH) {
            checkX = x;
            checkY = y-1;
        } else if (dir == SOUTH) {
            checkX = x;
            checkY = y+1;
        } else if (dir == WEST) {
            checkX = x-1;
            checkY = y;
        } else if (dir == EAST) {
            checkX = x+1;
            checkY = y;
        } else {
            throw "NOT IMPLEMENTED";
        }
        try
        {
            char next = lookup(field, checkX, checkY);
            if (blockage.has_value() && (*blockage).first == checkX && (*blockage).second == checkY) {
                next = '#';
            }
            if (next == '#') {
                if      (dir == NORTH)  dir = EAST;
                else if (dir == EAST)   dir = SOUTH;
                else if (dir == SOUTH)  dir = WEST;
                else if (dir == WEST)   dir = NORTH;
            } else if (next == '.') {
                x = checkX;
                y = checkY;
            } else {
                cout << format("don't know what to do with a {}\n", next);
            }
            return true;
        }
        catch(...)
        {
            return false;
        }
    }
    string _showdir() {
        if (dir == NORTH) return "NORTH";
        if (dir == WEST) return "WEST";
        if (dir == SOUTH) return "SOUTH";
        if (dir == EAST) return "EAST";
        return "UNKNOWN";
    }
    string show() {
        return format("[GUARD dir={} x={} y={}]", _showdir(), x, y);
    }
};

void printState(vector<string>& field, Guard& guard, map<pair<int,int>,int> visited) {
    string out;
    for(int y = 0; y < field.size(); y++) {
        for (int x =0; x < field.at(0).length(); x++) {
            if (x == guard.x && y == guard.y) {
                if (guard.dir == NORTH) out.push_back('^');
                if (guard.dir == WEST) out.push_back('<');
                if (guard.dir == EAST) out.push_back('>');
                if (guard.dir == SOUTH) out.push_back('v');
            } else if (visited[make_pair(x,y)] > 0) {
                out.push_back('X');
            } else {
                out.push_back(field.at(y).at(x));
            }
        }
        out.push_back('\n');
    }
    cout << out;
}

Direction turnRight(Direction dir) {
    switch (dir)
    {
        case NORTH: return EAST;
        case EAST : return SOUTH;
        case SOUTH: return WEST;
        case WEST : return NORTH;
        default: throw exception();
    }
}

bool blockAndSimulate(vector<string>& field, pair<int, int> block, pair<int, int> guardStart) {
    // return true if we made the guard loop
    Guard guard(guardStart.first, guardStart.second);
    map<pair<int,int>,set<Direction>> visited;
    for (int i = 0; ; i++) {
        if (!guard.step(field, block)) {
            return false;
        } else {
            try {
                set<Direction> before = visited.at(make_pair(guard.x, guard.y));
                if (auto r = before.find(guard.dir); r != before.end()) {
                    return true;
                }
            } catch(...) {}
            visited[make_pair(guard.x, guard.y)].insert(guard.dir);
        }
    }
    return true;
}

int main(int argc, char const *argv[])
{
    ifstream input(argv[1]);
    string line;
    vector<string> field;
    int x = 0;
    int y = 0;
    while (getline(input, line)) {
        int search = line.find('^');
        if (search != -1) {
            x = search;
            y = field.size();
            line.replace(search, 1, ".");
        }
        field.push_back(line);
    }
    Guard guard(x, y);
    map<pair<int,int>,int> visited;
    map<pair<int,int>,set<Direction>> previousTravel;
    visited[make_pair(x,y)] = 1;
    previousTravel[make_pair(x,y)] = set{NORTH};
    bool ok = true;
    int steps = 0;
    while(ok) {
        ok = guard.step(field);
        visited[make_pair(guard.x, guard.y)]++;
        if (auto r = previousTravel.find(make_pair(guard.x, guard.y)); r != previousTravel.end()) {
            set<Direction> helper = previousTravel[make_pair(x,y)];
        }
        previousTravel[make_pair(guard.x,guard.y)].insert(guard.dir);
        // printState(field, guard, visited);
        // this_thread::sleep_for(chrono::microseconds(100));
        steps++;
        // cout << "guard " << guard.show() << " took " << steps << " steps." << endl;
    }
    // cout << "guard visited " << visited.size() << " unique positions" << endl;

    int partTwo = 0;
    int len = visited.size();
    int cnt = 0;
    int per = 0;
    // cout << "len is " << len << endl;
    cout << "searching [" << flush;
    for (auto pair : visited) {
        if(blockAndSimulate(field, pair.first, make_pair(x,y))) {
            partTwo++;
        }
        cnt++;
        // cout << "count is now " << cnt << ". found " << partTwo << " possible blocking points." << endl;
        int old = per;
        per = (cnt * 100)/len;
        if (per > old) {
            cout << '=' << flush;
        }
        // if((((cnt * 100)/len)%5)==0) cout << "=" << flush;
    }
    cout << "]" << flush << endl;

    // cout << format("bounds are: {} by {}", field.at(0).length(), field.size()) << endl;
    cout << "guard visited " << visited.size() << " unique locations" << endl;
    cout << "part 2: " << partTwo << endl;
    return 0;
}
