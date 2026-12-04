#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int solve_1(const std::vector<std::string>& list) {
    // general idea, walk line by line until you find a '#',
    // once you find it you check other three corners
    int n = list.size();
    int m = list[0].size();
    int result = 0;
    int top_left = -1;
    int top_right = -1; 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (list[i][j] != '#') continue;
            if (top_left == -1) {
                top_left = j;
            }
            
            for (int h = j+1; h < m; h++) {
                if (list[i][h] == '#') {
                    top_right = h;
                    //check on the bottom corners
                    int bottom_left = i + (top_right - top_left);
                    int bottom_right = i + (top_right - top_left);

                    if (bottom_left < n && bottom_right < n 
                            && list[bottom_left][top_left] == list[bottom_right][top_right]
                            && list[bottom_left][top_left] == '#') {
                        result++;
                    }
                 }
            }
            top_left = -1;
        }
    }
    return result;
}

int solve_2(const std::vector<std::string>& list) {
    // general idea, i want to spot them in a circular order
    // top left -> top right -> bottom right -> bottom left
    // trying to keep the same distances
    
    int n = list.size();
    int m = list[0].size();
    int result = 0;
    int top_left = -1;
    int top_right = -1; 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (list[i][j] != '#') continue;
            
            if (top_left == -1) {
                top_left = j;
            }
            for (int h = j+1; h < m; h++) {
                if (list[i][h] != '#') {
                    continue;
                }

                top_right = h;
                //check on the bottom corners
                int bottom_left = i + (top_right - top_left);
                int bottom_right = i + (top_right - top_left);

                if (bottom_left < n && bottom_right < n 
                        && list[bottom_left][top_left] == list[bottom_right][top_right]
                        && list[bottom_left][top_left] == '#') {
                    result++;
                }
            }

            for (int k = i+1; k < n; k++) {
                for (int h = j+1; h < m; h++) {
                    if (list[k][h] != '#') continue;
                    int d_i = k - i;
                    int d_j = h - j;
                    // bottom right
                    if (k + d_j >= n || h - d_i < 0) continue;
                    if (list[k+d_j][h-d_i] != '#') continue;
                    // bottom left
                    if (k + d_j - d_i < 0 || h - d_i - d_j < 0) continue;
                    if (list[k+d_j-d_i][h-d_i-d_j] != '#') continue;
                    result++;
                }
            }
            top_left = -1;
        }
    }
    return result;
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
