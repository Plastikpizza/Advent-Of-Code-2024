#include<iostream>
#include<fstream>
#include<map>
#include<regex>
#include<set>
#include<algorithm>

using namespace std;

bool pagesOrdered(vector<int>& pages, map<int, set<int>>& rules) {
    for (int i = 0; i < pages.size(); i++) {
        for (int j = i; j < pages.size(); j++) {
            int pageA = pages[i];
            int pageB = pages[j];
            if (auto r = rules[pageB].find(pageA); r != rules[pageB].end()) {
                return false;
            }
        }
    }
    return true;
}

void orderPages(vector<int>& pages, map<int, set<int>>& rules) {
    while(!pagesOrdered(pages, rules)) {
        for (int i = 0; i < pages.size(); i++) {
            for (int j = i; j < pages.size(); j++) {
                int pageA = pages[i];
                int pageB = pages[j];
                if (auto r = rules[pageB].find(pageA); r != rules[pageB].end()) {
                    // swap pageB and pageA
                    iter_swap(pages.begin()+i, pages.begin()+j);
                }
            }
        }
    }
}

int main(int argc, char const *argv[])
{
    ifstream input(argv[1]);
    string line;
    regex regRule("(\\d+)\\|(\\d+)");
    smatch regRuleMatch;
    map<int, set<int>> rules;
    int parsePhase = 0;
    int partOne = 0;
    int partTwo = 0;
    while(getline(input, line)) {
        if (line == "") {
            parsePhase++;
        } else if (parsePhase == 0) {
            // parse rules
            cout << "line: " << line << endl;
            if (regex_match(line, regRuleMatch, regRule)) {
                int before = stoi(regRuleMatch[1].str());
                int after = stoi(regRuleMatch[2].str());
                rules[before].insert(after);
            } else {
                cout << "no match for '" << line << "'" << endl;
            }
        } else {
            // parse updates
            vector<int> pages;
            int start = 0;
            int end = 0;
            string sub;
            while(true) {
                end = line.find(',', start);
                sub = line.substr(start, end-start);
                cout << "substr: " << sub << endl;
                pages.push_back(stoi(sub));
                start = end+1;
                if (end == -1) break;
            }
            // check if page order is rule compliant
            bool ok = pagesOrdered(pages, rules);
            
            if (ok) {
                cout << "found ok order!" << endl;
                int middle = pages[pages.size()/2];
                cout << "middle element is " << middle << endl;
                partOne += middle;
            } else {
                // part 2
                orderPages(pages, rules);
                int middle = pages[pages.size()/2];
                cout << "middle element is " << middle << endl;
                partTwo += middle;
            }

        }
        cout << "part 1: " << partOne << endl;
        cout << "part 2: " << partTwo << endl;
    }
    return 0;
}
