#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <array>
#include <algorithm>

constexpr std::array<char,6> WAYPOINTS = {'r','o','y','g','b','v'};
constexpr int N = static_cast<int>(WAYPOINTS.size());

int index_of(char c) {
    for (int i = 0; i < 6; ++i) {
        if (WAYPOINTS[i] == c) return i;
    }
    return -1;
}

int forward_dist(int from, int to) {
    int d = (to - from + 6) % 6;
    return d ? d : 6;
}

int fast_solve_1(const std::string& s) {
    int total = 0, from = 0;
    for (char c: s) {
        int to = index_of(c);
        total += forward_dist(from,to);
        from = to;
    }
    return total;
}


int fast_solve_2(const std::string& s) {
    std::unordered_map<char, int> counts;
    for (char c : s) {
        counts[c]++;
    }

    int result = 0;
    int from = index_of('r');

    while (!counts.empty()) {
        auto best = std::max_element(counts.begin(), counts.end(), [&](const auto& a, const auto& b) {
            return forward_dist(from, index_of(a.first)) < forward_dist(from, index_of(b.first));
        });

        char to = best->first;
        int freq = best->second;
        
        result += forward_dist(from, index_of(to)) + (freq - 1) * N;

        from = index_of(to);
        counts.erase(best);
    }

    return result;
}


int main() {
    std::ifstream f("input.txt");

    if (!f.is_open()) {
        std::cerr << " Error opening the file!";
        return 1;
    }

    std::string input;
    std::getline(f,input);
    f.close();
    
    std::cout << fast_solve_1(input) << std::endl;
    std::cout << fast_solve_2(input) << std::endl;
}
