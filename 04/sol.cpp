#include <fstream>
#include <iostream>
#include <string>
#include <vector>


int find_min_k(const std::string& s) {
    int k = 1;
    for (; k < s.size(); ++k) {
        // in this loop we check each possible k
        char pattern[k];
        for (int h = 0; h < k; ++h) {
            pattern[h] = '_';
        }
        int j = 0;
        for (; j < s.size(); ++j) {
            if (s[j] == '?') continue;

            if (pattern[j%k] != '_' && pattern[j%k] != s[j]) {
                break;
            }
            pattern[j%k] = s[j];
        }

        if (j == s.size()) break;
    }
    return k;
}

int solve_1(const std::vector<std::string>& list) {
    
    int result = 0;
    for (int i = 0; i < list.size(); ++i) {
        result += find_min_k(list[i]);
    }
    return result;
}

int solve_2(const std::vector<std::string>& list) {

    //we need to merge all string into one big string
    std::string s;
    for (std::string tmp: list) {
        s.append(tmp);
    }
    return find_min_k(s);
}

int main() {
    std::ifstream f("input.txt");
    //std::ifstream f("second_input.txt");

    if (!f.is_open()) {
        std::cerr << " Error opening the file!";
        return 1;
    }

    std::string s;

    std::vector<std::string> list;
    while (std::getline(f,s)) {
        if (s.empty()) continue;
        list.push_back(s);
    }

    f.close();

    std::cout << solve_1(list) << std::endl;
    std::cout << solve_2(list) << std::endl;
}

