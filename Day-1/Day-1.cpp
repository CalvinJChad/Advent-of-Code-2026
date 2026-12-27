// AdventOfCode-Day1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
//#include <map>
#include <unordered_map>

using namespace std;

pair<int, size_t> mostCommonIDs[3] = { {-1, 0}, {-1, 0}, {-1, 0} };
pair<int, size_t> leastCommonIDs[3] = { {-1, 999}, {-1, 999}, {-1, 999} };

unordered_map<int, size_t> idCount;

void mostCommon(int id)
{
    size_t count = idCount[id];

    int swapIndex = -1;
    for (int i = 2; i >= 0; --i)
    {
        if (count <= mostCommonIDs[i].second) break;

        swapIndex = i;
    }

    if (swapIndex < 0) return;

    pair<int, size_t> temp = { id, count };
    for (int i = swapIndex; i <= 2; ++i)
    {
        if (temp.first == id && i != swapIndex) break;  // Make sure there aren't duplicate IDs in array.
        swap(temp, mostCommonIDs[i]);
    }
}

void determineLeastCommon()
{
    // Calling this function after all the ids and their counts have been added to a map.

    for (auto it = idCount.begin(); it != idCount.end(); it++)
    {
        const auto id = it->first;
        const auto count = it->second;

        int swapIndex = -1;
        for (int i = 2; i >= 0; --i)
        {
            if (count >= leastCommonIDs[i].second) break;

            swapIndex = i;
        }

        if (swapIndex == -1) continue;

        pair<int, size_t> temp = { id, count };
        for (int i = swapIndex; i <= 2; ++i)
        {
            swap(temp, leastCommonIDs[i]);
        }
    }
}

int main()
{
    string inText;
    ifstream ReadInput("D:/repos/Advent-of-Code-2026/Day-1/day1_Input.txt");

    while (getline(ReadInput, inText))
    {
        cout << inText << "\n";

        int id = stoi(inText);

        idCount[id]++;

        mostCommon(id);
    }

    determineLeastCommon();

    cout << "most common pairs:\n";

    int answer1 = 1;
    for (int i = 0; i <= 2; ++i)
    {
        cout << mostCommonIDs[i].first << " (" << mostCommonIDs[i].second << ")\n";
        answer1 *= mostCommonIDs[i].first;
    }

    cout << "Answer (most common ID product): " << answer1 << "\n";

    int answer2 = 1;
    for (int i = 0; i <= 2; ++i)
    {
        cout << leastCommonIDs[i].first << " (" << leastCommonIDs[i].second << ")\n";
        answer2 *= leastCommonIDs[i].first;
    }

    cout << "Answer (least common ID product): " << answer2 << "\n";
}
