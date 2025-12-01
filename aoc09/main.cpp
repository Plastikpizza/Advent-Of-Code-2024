#include<iostream>
#include<fstream>
#include<vector>
#include<optional>

using namespace std;

const int EMPTY = -1;

uint findNext(int val, vector<int>& list, int start) {
    for (uint i = start; i < list.size(); i++) {
        if (list[i] == val) return i;
    }
    return -1;
}

struct Block {
    int id;
    int start;
    int end;
    int length() {return (end-start)+1;}
    void show() {
        cout << "[BLOCK " << id << " from " << start << " to " << end << "]" << endl;
    }
};

Block findBlockForward(vector<int> drive, int blockId, int minsize=0) {
    for (int i = 0; i < drive.size(); i++){
        if (drive[i] == blockId) {
            int j = i+1;
            for (; j < drive.size(); j++) {
                if (drive[j] != blockId) break;
            }
            if ((j - i) >= minsize) return Block{blockId, i, j-1};
        }        
    }
    return Block{-2, 0, 0};
}

Block findBlockBackward(vector<int> drive, int blockId) {
    for (int i = drive.size()-1; i >= 0; i--){
        if (drive[i] == blockId) {
            int j = i-1;
            for (; j >= 0; j--) {
                if (drive[j] != blockId) break;
            }
            return Block{blockId, j+1, i};
        }        
    }
    return Block{-2, 0, 0};
}

void moveBlock(vector<int>& drive, Block& origin, Block& target) {
    if (origin.length() > target.length()) {
        throw "target area to small for origin block";
    }
    int len = origin.length();
    for (int i = 0; i < len; i++) {
        drive[target.start + i] = drive[origin.start + i];
        drive[origin.start + i] = EMPTY;
    }
}

ulong checksum(vector<int>& drive) {
    unsigned long sum = 0;
    int i = 0;
    for (int el : drive) {
        if (el > -1) sum += i * el;
        i++;
    }
    return sum;
}

int main(int argc, char const *argv[])
{
    fstream input(argv[1]);
    string line;
    int cur_id = 0;
    vector<int> drive;
    while (getline(input, line))
    {
        bool isFile = true;
        for(char c : line) {
            int n = (int) (c - '0');
            for (int i = 0; i < n; i++) {
                if (isFile) {
                    drive.push_back(cur_id);
                } else {
                    drive.push_back(EMPTY);
                }
            }
            if (isFile) cur_id++;
            isFile = !isFile;
        }
    }
    auto drive2 = drive;
    int emptySpot = findNext(EMPTY, drive, 0);
    while(emptySpot != -1) {
        drive[emptySpot] = drive.back();
        drive.pop_back();
        emptySpot = findNext(EMPTY, drive, 0);
    }
    cout << "part 1: " << checksum(drive) << endl; 
    int lastId = -1;
    for (int i = drive2.size()-1; i>=0; i--) {
        if (drive2[i] != EMPTY) {
            lastId = drive2[i];
            break;
        }
    }
    int curId = lastId;
    while(curId > 0) {
        Block curBlock = findBlockBackward(drive2, curId);
        Block freeBlock = findBlockForward(drive2, EMPTY, curBlock.length());
        if (freeBlock.id > -2 && freeBlock.start < curBlock.start) {
            moveBlock(drive2, curBlock, freeBlock);
        } 
        else {
        }
        curId--;
    }
    cout << "part 2: " << checksum(drive2) << endl;

    return 0;
}