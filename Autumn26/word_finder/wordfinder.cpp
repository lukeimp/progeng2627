#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int search_line(const std::string& line, const std::string& word) {
    if (word.size() > line.size()) {
        return -1;
    }

    for (int i = 0; i <= (int)(line.size() - word.size()); i++) {
        bool matching = true;

        for (int j = 0; j < (int)word.size() && matching; j++) {
            if (line[i + j] != word[j]) {
                matching = false;
            }
        }

        if (matching) {
            return i;
        }
    }

    return -1;
}

std::string find_column(const std::vector<std::string>& grid, int column) {
    std::string col;

    for (int i = 0; i < (int)grid.size(); i++) {
        col.push_back(grid[i][column]);
    }

    return col;
}

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    for (int i = 0; i < (int)grid.size(); i++) {
        solution.push_back(std::string(grid[i].size(), '#'));
    }

    for (int w = 0; w < (int)words.size(); w++) {
        bool found = false;

        for (int r = 0; r < (int)grid.size() && !found; r++) {
            int col = search_line(grid[r], words[w]);
            if (col != -1) {
                for (int k = 0; k < (int)words[w].size(); k++) {
                    solution[r][col + k] = words[w][k];
                }
                found = true;
            }
        }

        for (int c = 0; c < (int)grid[0].size() && !found; c++) {
            int row = search_line(find_column(grid, c), words[w]);
            if (row != -1) {
                for (int k = 0; k < (int)words[w].size(); k++) {
                    solution[row + k][c] = words[w][k];
                }
                found = true;
            }
        }

        if (!found) {
            not_found.push_back(words[w]);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::string> grid;
    std::vector<std::string> words;
    std::vector<std::string> solution;
    std::vector<std::string> not_found;
    std::ifstream grid_file;
    std::ifstream words_file;
    std::string temp_line;

    grid_file.open(argv[1]);
    if (!grid_file.is_open()) {
        std::cout << "error, couldn't open grid file" << std::endl;
        return EXIT_FAILURE;
    }

    while (std::getline(grid_file, temp_line)) {
        grid.push_back(temp_line);
    }
    grid_file.close();

    words_file.open(argv[2]);
    if (!words_file.is_open()) {
        std::cout << "error, couldn't open words file" << std::endl;
        return EXIT_FAILURE;
    }

    while (std::getline(words_file, temp_line)) {
        words.push_back(temp_line);
    }
    words_file.close();

    find_words(grid, words, solution, not_found);

    std::cout << "Solution:" << std::endl;
    for (int i = 0; i < (int)solution.size(); i++) {
        std::cout << solution[i] << std::endl;
    }

    std::cout << "Not found:" << std::endl;
    for (int i = 0; i < (int)not_found.size(); i++) {
        std::cout << not_found[i] << std::endl;
    }

    return 0;
}
