#include <cmath>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

enum State {
    S = 0,
    I,
    R
};

int main() {
    const int HEIGHT = 50;
    const int WIDTH = 50;
    const int TOTAL = HEIGHT * WIDTH;
    const double BETA = 0.3;  
    const double GAMMA = 0.05;  

    random_device rnd;
    mt19937 mt(rnd());
    uniform_int_distribution<> dist_y(0, HEIGHT - 1);
    uniform_int_distribution<> dist_x(0, WIDTH - 1);
    uniform_real_distribution<> dist_prob(0.0, 1.0);

    vector<vector<int>> grid(HEIGHT, vector<int>(WIDTH, S));
    vector<vector<int>> next_grid(HEIGHT, vector<int>(WIDTH, S));

    int placed = 0;
    while (placed < 2) {
        int y = dist_y(mt);
        int x = dist_x(mt);
        if (grid[y][x] == S) {
            grid[y][x] = I;
            placed++;
        }
    }

    ofstream ofs("sir_result.csv");
    if (!ofs) {
        cerr << "ファイルを開けませんでした。" << endl;
        return 1;
    }
    ofs << "step,S,I,R\n";

    const int dy[8] = {-1, -1, -1,  0, 0,  1, 1, 1};
    const int dx[8] = {-1,  0,  1, -1, 1, -1, 0, 1};

    int step = 0;
    while (true) {
        int count_s = 0, count_i = 0, count_r = 0;
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                if (grid[y][x] == S) count_s++;
                else if (grid[y][x] == I) count_i++;
                else if (grid[y][x] == R) count_r++;
            }
        }

        ofs << step << ","
            << static_cast<double>(count_s) / TOTAL << ","
            << static_cast<double>(count_i) / TOTAL << ","
            << static_cast<double>(count_r) / TOTAL << "\n";

        if (count_i == 0) {
            break;
        }

        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                int cur = grid[y][x];

                if (cur == S) {
                    int infected_neighbors = 0;
                    for (int d = 0; d < 8; ++d) {
                        int ny = y + dy[d];
                        int nx = x + dx[d];
                        if (0 <= ny && ny < HEIGHT && 0 <= nx && nx < WIDTH) {
                            if (grid[ny][nx] == I) {
                                infected_neighbors++;
                            }
                        }
                    }
                    double p_infect = 1.0 - pow(1.0 - BETA, infected_neighbors);
                    next_grid[y][x] = (dist_prob(mt) < p_infect) ? I : S;
                } else if (cur == I) {
                    next_grid[y][x] = (dist_prob(mt) < GAMMA) ? R : I;
                } else {
                    next_grid[y][x] = R;
                }
            }
        }

        grid = next_grid;
        step++;
    }

    cout << "完了: " << step << " ステップで収束しました（sir_result.csv を出力）。" << endl;
    return 0;
}