#include<iostream>
#include<fstream>
#include<regex>
#include<vector>
#include<map>

using namespace std;

struct Robot {
    int x, y, vx, vy;
    void step(int roomX, int roomY) {
        x += vx;
        y += vy;
        if (x >= roomX) x -= roomX;
        if (y >= roomY) y -= roomY;
        if (x < 0) x += roomX;
        if (y < 0) y += roomY;
    }
};

ostream& operator << (ostream& out, const Robot& robot) {
    out << "Robot at " << robot.x << ", " << robot.y;
    return out;
}

bool onGrid(Robot& robot, int roomX, int roomY) {
    return (robot.x == (roomX/ 2)) || (robot.y == (roomY / 2));
}

int quadrant(Robot& robot, int roomX, int roomY) {
    int lx = (roomX+1) / 2;
    int ly = (roomY+1) / 2;
    int qx = robot.x / lx;
    int qy = robot.y / ly;
    return qx + 2*qy;
}

string show(vector<Robot>& robots, int roomX, int roomY) {
    string result;
    for (int y = 0; y < roomY; y++) {
        for (int x = 0; x < roomX; x++) {
            int c = 0;
            for (auto r: robots) {
                if (r.x == x && r.y == y) {
                    c++;
                }
            }
            if (c > 0) result += to_string(c);
            else result += '.';
        }
        result += '\n';
    }
    return result;
}

int main(int argc, char const *argv[])
{
    ifstream input(argv[1]);
    const int roomX = stoi(argv[2]);
    const int roomY = stoi(argv[3]);
    string line;
    regex lineRegEx("p=(.*),(.*) v=(.*),(.*)");
    smatch lineRegMatch;
    vector<Robot> robots; 
    while(getline(input, line)) {
        if(regex_match(line, lineRegMatch, lineRegEx)) {
            int px = stoi(lineRegMatch[1].str());
            int py = stoi(lineRegMatch[2].str());
            int vx = stoi(lineRegMatch[3].str());
            int vy = stoi(lineRegMatch[4].str());
            cout << px << ", " << py << " - " << vx << ", " << vy << endl;
            robots.push_back(Robot{px, py, vx, vy});
        }
    }
    vector<Robot> robotsCopy = vector<Robot>(robots); 
    for (int i = 0; i < 100; i++) {
        for (auto& robot : robots) {
            robot.step(roomX, roomY);
            cout << robot << endl;
        }
        cout << "--- next round --- " << endl;
    }
    map<int, int> quadrants;
    for (auto& robot : robots) {
        if (!onGrid(robot, roomX, roomY)) {
            cout << robot << " is in q" << quadrant(robot, roomX, roomY) << endl;
            quadrants[quadrant(robot, roomX, roomY)]++;
        }
    }
    int product = 1;
    for (auto pair : quadrants) {
        cout << pair.first << " - " << pair.second << endl;
        product *= pair.second;
    }
    cout << "part 1: " << product << endl;
    robots = robotsCopy;
    for(int turn = 0;;turn++) {
        for (auto& robot : robots) {
            robot.step(roomX, roomY);
        }
        quadrants.clear();
        for (auto& robot : robots) {
            if (!onGrid(robot, roomX, roomY)) {
                // cout << robot << " is in q" << quadrant(robot, roomX, roomY) << endl;
                quadrants[quadrant(robot, roomX, roomY)]++;
            }
        }
        string output = show(robots, roomX, roomY);
        // trial and error result:
        if ((output.find("1111111111") != -1)) {
            cout << "--- Turn: " << turn+1 << " --- " << endl;
            cout << output << endl;
            break;
        }
    }
    return 0;
}