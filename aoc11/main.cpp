#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <memory>
#include <map>

using namespace std;

shared_ptr<list<string>> blink(shared_ptr<list<string>> stones, shared_ptr<map<string, list<string>>> cache = nullptr)
{
    shared_ptr<list<string>> result = make_shared<list<string>>();
    for (auto stone : *stones)
    {
        if (stone == "0")
        {
            // stone = "1";
            result->push_back("1");
        }
        else if (stone.length() % 2 == 0)
        {
            // append stones
            if (cache != nullptr)
            {
                try
                {
                    auto lookup = cache->at(stone);
                    for (auto part : lookup)
                    {
                        result->push_back(part);
                    }
                }
                catch (const std::exception &e)
                {
                    auto p1 = stone.substr(0, stone.length() / 2);
                    auto p2 = to_string(stoul(stone.substr(stone.length() / 2, stone.length())));

                    cache->operator[](stone).push_back(p1);
                    cache->operator[](stone).push_back(p2);

                    result->push_back(p1);
                    result->push_back(p2);
                }
            }
            else
            {
                auto p1 = stone.substr(0, stone.length() / 2);
                auto p2 = to_string(stoul(stone.substr(stone.length() / 2, stone.length())));
                result->push_back(p1);
                result->push_back(p2);
            }
        }
        else
        {
            if (cache != nullptr)
            {
                try
                {
                    auto lookup = cache->at(stone);
                    for (auto part : lookup)
                    {
                        result->push_back(part);
                    }
                }
                catch (const std::exception &e)
                {
                    auto p1 = to_string(stoul(stone) * (unsigned long)2024);

                    cache->operator[](stone).push_back(p1);

                    result->push_back(p1);
                }
            }
            else
            {
                result->push_back(to_string(stoul(stone) * (unsigned long)2024));
            }
        }
    }
    return result;
}

shared_ptr<list<string>> blink(string& stone, shared_ptr<map<string, list<string>>> cache = nullptr) {
    shared_ptr<list<string>> helper = make_shared<list<string>>();
    helper->push_back(stone);
    return blink(helper, cache);
}

int main(int argc, char const *argv[])
{
    fstream input(argv[1]);
    string line;
    shared_ptr<list<string>> stones = make_shared<list<string>>();
    shared_ptr<list<string>> stones2 = stones;
    shared_ptr<map<string,list<string>>> cache = make_shared<map<string,list<string>>>();
    while (getline(input, line))
    {
        string stone;
        for (char c : line)
        {
            if (c == ' ')
            {
                stones->push_back(stone);
                stone.clear();
            }
            else
            {
                stone += c;
            }
        }
        if (stone.length() > 0)
        {
            stones->push_back(stone);
        }
    }
    for (int i = 0; i < 25; i++)
    {
        stones = blink(stones);
        for (auto stone : *stones)
        {
            cout << stone << " ";
        }
        cout << endl;
    }
    cout << "part 1: " << stones->size() << endl;

    shared_ptr<map<string, ulong>> current = make_shared<map<string,ulong>>();
    for (auto i : *stones2) {
        current->operator[](i)++;
    }
    for (ulong i = 0; i < 75; i++)
    {
        cout << "iteration: " << i << endl;
        shared_ptr<map<string, ulong>> next = make_shared<map<string,ulong>>();
        for (pair<string, ulong> pair : *current)
        {
            cout << pair.first << ": " << pair.second << endl;
            auto result = blink(pair.first, cache);
            for (string s : *result) {
                (*next)[s]+=pair.second;
            }
        }
        current = next;
    }
    ulong count = 0;
    for (pair<string, long> p : *current) {
        count += p.second;
    }
    cout << "part 2: " << count << endl;
    return 0;
}
