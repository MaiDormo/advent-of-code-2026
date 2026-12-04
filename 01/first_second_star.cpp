#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int solve_1(std::vector<int>& list) {

    std::unordered_map<int,int> counts;

    for (int n: list) {
        counts[n]++;
    }

    std::vector<std::vector<int>> buckets(list.size() + 1);
    for (const auto& [num,freq] : counts) {
        buckets[freq].push_back(num);
    }

    int result = 1;
    int selected = 0;
    for (int freq = buckets.size() - 1; freq >= 0 && selected < 3; --freq) {
        for (int num : buckets[freq]) {
            result *= num;
            selected++;
            if (selected == 3)
                return result;
        }
    }


    return result;
}

int solve_2(std::vector<int>& list) {

    std::unordered_map<int,int> counts;

    for (int n: list) {
        counts[n]++;
    }

    std::vector<std::vector<int>> buckets(list.size() + 1);
    for (const auto& [num,freq] : counts) {
        buckets[freq].push_back(num);
    }

    int result = 1;
    int selected = 0;
    for (int freq = 0; freq <= (buckets.size() - 1) && selected < 3; ++freq) {
        for (int num : buckets[freq]) {
            result *= num;
            selected++;
            if (selected == 3)
                return result;
        }
    }


    return result;
}

int main() {
    std::ifstream f("input.txt");

    if (!f.is_open()) {
        std::cerr << " Error opening the file!";
        return 1;
    }

    std::string s;

    std::vector<int> list;
    while (std::getline(f,s)) {
        if (s.empty()) continue;
        int num = std::stoi(s);
        list.push_back(num);
    }

    f.close();

    //std::cout << solve_1(list) << std::endl;
    std::cout << solve_2(list) << std::endl;
}
