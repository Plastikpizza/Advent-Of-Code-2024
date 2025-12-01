#include<iostream>
#include<fstream>
#include<map>
#include<set>
#include<vector>
#include<format>
#include<assert.h>
#include<memory>

using namespace std;

typedef pair<int, int> coord;

vector<coord> neighborhood(coord loc) {
    int x = loc.first;
    int y = loc.second;
    vector<coord> res;
    // for (int dx = -1; dx < 2; dx++) {
    //     for (int dy = -1; dy < 2; dy++) {
    //         if(!(dx == 0 && dy == 0)) res.push_back(make_pair(x+dx,y+dy));
    //     }
    // }
    res.push_back(make_pair(x-1, y  ));
    res.push_back(make_pair(x+1, y  ));
    res.push_back(make_pair(x  , y+1));
    res.push_back(make_pair(x  , y-1));
    return res;
}

string show(coord loc) {
    return format("({},{})", loc.first, loc.second);
    // return string("change me");
}

struct Journey {
    coord currently;
    shared_ptr<Journey> prev;
    int level;

    Journey(coord pos, int level) : currently(pos), level(level) {};
    Journey(Journey* p) : currently(p->currently), prev(p->prev), level(p->level){};
    Journey(coord pos, shared_ptr<Journey> prev, int level) : currently(pos), prev(prev), level(level){
        // this->currently = pos;
        // this->prev = prev;
        // this->level = level;
    }

    string show() {
        return format("Journey at level {} currently at location {}", level, ::show(currently));
    }

    void step(map<coord, int>& field, vector<shared_ptr<Journey>>& open) {
        for(auto coord : neighborhood(currently)) {
            try
            {
                if (field.at(coord) == (level+1)) {
                    open.push_back(make_shared<Journey>(coord, make_shared<Journey>(this), level+1));
                    // Journey* i = &open.at(open.size()-1);
                    // i->currently = coord;
                    // i->prev = this;
                    // i->level = level+1;
                }
            }
            catch(const std::exception& e)
            {
                // std::cerr << e.what() << '\n';
            }
            
        }
    }
    Journey* start() {
        // cout << "in `start`" << endl;
        if (prev == nullptr) {
            // cout << "prev is nullptr" << endl;
            return this;
        } else if (prev->currently == this->currently) {
            cout << "this should not happen!" << endl;
        } else {
            try
            {
                // cout << "from " << show() << " to " << prev->show() << endl;
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
            }
            return prev->start();
        }
    }
};

int main(int argc, char const *argv[])
{
    assert(argc > 1);
    string line;
    ifstream input(argv[1]);
    map<coord, int> field;
    vector<shared_ptr<Journey>> open;
    for (int y = 0; getline(input, line); y++) {
        int x = 0;
        for (char c : line) {
            field[make_pair(x,y)] = (int) c - '0';
            if (c == '0') {
                open.push_back(make_shared<Journey>(make_pair(x,y), 0));
            }
            x++;
        }
    }
    // for(auto& l : neighborhood(make_pair(0,1))) {
    //     cout << show(l) << endl;
    // }
    // vector<shared_ptr<Journey>> oldOpen; 
    for (int i = 0; i < 9; i++) {

        cout << "--- " << i << " ---" << endl;
        for (auto j : open) {
            cout << j->show() << "\n";
        }

        vector<shared_ptr<Journey>> nextOpen;
        for (int i = 0; i < open.size(); i++) {
            shared_ptr<Journey> j = open[i];
            j->step(field, nextOpen);
        }
        // oldOpen.insert(oldOpen.end(), open.begin(), open.end());
        open = nextOpen;
    }
    map<pair<coord, coord>, int> scores;
    map<coord, set<coord>> reachableTops;
    for (auto j : open) {
        Journey* i = j->start();
        // assert(&j != i);
        // int score = scores.at(make_pair(j.currently, i->currently))
        scores[make_pair(j->currently, i->currently)]++;
        reachableTops[i->currently].insert(j->currently);
    }
    // part 1
    uint score = 0;
    for (auto a : reachableTops) {
        cout << show(a.first) << " can reach:" << endl;
        score += a.second.size();
        for (auto b : a.second) {
            cout << " - " << show(b) << endl;
        }
    }
    // part 2
    map<coord, uint> scores2;
    uint p2 = 0;
    for (auto a : scores) {
        // cout << show(a.first.second) << " to " << show(a.first.first) << " : " << a.second << endl;
        scores2[a.first.second]+=a.second;
        // cout << show(a.first.second) << " += " << a.second << endl;
        p2 += a.second;
    }
    cout << "part 1: " << score << endl;
    cout << "part 2: " << p2 << endl;
    return 0;
}