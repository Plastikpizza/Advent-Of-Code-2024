#include<regex>
#include<fstream>
#include<iostream>
#include<vector>
#include<set>
#include<map>

using namespace std;

struct Coord {
    unsigned long x, y;
    bool operator < (const Coord& other) const {if (x < other.x) {return true;} else return y < other.y;}
    Coord operator - (const Coord& other) {return Coord{x-other.x, y-other.y};}
    Coord operator + (const Coord& other) {return Coord{x+other.x, y+other.y};}
    Coord operator / (const Coord& other) {return Coord{x/other.x, y/other.y};}
    Coord operator / (const unsigned long scalar) {return Coord{x/scalar, y/scalar};}
    Coord operator * (const Coord& other) {return Coord{x*other.x, y*other.y};}
    Coord operator * (const unsigned long scalar) {return Coord{x*scalar, y*scalar};}
    Coord operator % (const Coord& other) {return Coord{x%other.x, y%other.y};}
    bool operator == (const Coord& other) {return x==other.x && y==other.y;}
    
};

ostream& operator << (ostream& out, const Coord& coord) {
        out << "("<<coord.x<<", " << coord.y<< ")";
        return out;
    }

struct ClawMachine {
    Coord buttonA;
    Coord buttonB;
    Coord prize;
};

Coord cramer(ClawMachine& cm) {
    long a_x, a_y, b_x, b_y, p_x, p_y;
    a_x = cm.buttonA.x;
    a_y = cm.buttonA.y;
    b_x = cm.buttonB.x;
    b_y = cm.buttonB.y;
    p_x = cm.prize.x;
    p_y = cm.prize.y;
    unsigned long x = (p_x*b_y-b_x*p_y)/(a_x*b_y-b_x*a_y);
    unsigned long y = (a_x*p_y-p_x*a_y)/(a_x*b_y-b_x*a_y);
    Coord potres = Coord{x, y};
    if ((cm.buttonA * x) + (cm.buttonB * y) == cm.prize) {
        return potres;
    }
    return Coord{0,0};
}

int main(int argc, char const *argv[])
{
    ifstream input(argv[1]);
    string line;
    unsigned long nline = 0;
    regex buttonRegex("Button [A|B]: X(.+), Y(.+)");
    smatch buttonRegMatch;
    regex prizeRegex("Prize: X=(.+), Y=(.+)");
    smatch prizeRegMatch;
    vector<ClawMachine> clawmachines;
    ClawMachine curClaw;
    while(getline(input, line)) {
        if (nline % 4 == 0) {
            // Button A
            if (regex_match(line, buttonRegMatch, buttonRegex)) {
                unsigned long x  = stoi(buttonRegMatch[1].str());
                unsigned long y  = stoi(buttonRegMatch[2].str());
                curClaw.buttonA = Coord{x,y};
            } else {
                cout << "no match for '" << line << "'" << endl;
            }
        } else if (nline % 4 == 1) {
            // Button B
            if (regex_match(line, buttonRegMatch, buttonRegex)) {
                unsigned long x  = stoi(buttonRegMatch[1].str());
                unsigned long y  = stoi(buttonRegMatch[2].str());
                curClaw.buttonB = Coord{x,y};
            } else {
                cout << "no match for '" << line << "'" << endl;
            }
        } else if (nline % 4 == 2) {
            // Prize:
            if (regex_match(line, prizeRegMatch, prizeRegex)) {
                unsigned long x  = stoi(prizeRegMatch[1].str());
                unsigned long y  = stoi(prizeRegMatch[2].str());
                curClaw.prize = Coord{x,y};
            } else {
                cout << "no match for '" << line << "'" << endl;
            }
            clawmachines.push_back(curClaw);
        } else if (nline % 4 == 3) {
        }
        nline++;
    }
    
    Coord cost{3,1};
    
    unsigned long totalcost = 0;
    for (ClawMachine cm : clawmachines) {
        for (unsigned long apush = 0; apush < 100; apush++) {
            Coord p1 = cm.buttonA * apush;
            Coord p2 = (cm.prize - p1);
            if (p2 % cm.buttonB == Coord{0,0}) {
                Coord div = (p2 / cm.buttonB);
                if (div.x == div.y) {
                    cout << apush << " * " << cm.buttonA << " + " << (p2 / cm.buttonB).x << " * " << cm.buttonB << endl;
                    unsigned long bpush = div.x;
                    Coord tokens = cost * Coord{apush, bpush};
                    totalcost += tokens.x + tokens.y;
                }
            }
        }
    }
    cout << "part 1: " << totalcost << endl;

    totalcost = 0;
    for (ClawMachine cm : clawmachines) {
        cm.prize = cm.prize + Coord{10000000000000,10000000000000};
        Coord tokens = cramer(cm) * Coord{3,1};
        totalcost += tokens.x + tokens.y;
    }
    cout << "part 2: " << totalcost << endl;
    return 0;
}
