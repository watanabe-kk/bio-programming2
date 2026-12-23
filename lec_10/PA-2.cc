#include <cstdlib>
#include <iostream>
#include <unistd.h>
#include <vector>

using namespace std;

constexpr int H = 20;
constexpr int W = 20;
constexpr int MAX_STEPS = 100;

void print_board(const vector<vector<int>>& board, int step) {
    system("clear");
    cout << "Step: " << step << " / " << MAX_STEPS << "\n";
    for (int x = 0; x < H; ++x) {
        for (int y = 0; y < W; ++y) {
            if (board[x][y] == 1) {
                cout << '#';
            } else {
                cout << ' ';
            }
        }
        cout << '\n';
    }
    cout << flush;
}

int count_neighbors(const vector<vector<int>>& board, int x, int y) {
    int alive = 0;
    for (int u = x - 1; u <= x + 1; ++u) {
        for (int v = y - 1; v <= y + 1; ++v) {
            if (u == x && v == y) {
                continue;  // 自分自身は除外
            }
            if (u >= 0 && u < H && v >= 0 && v < W) {
                alive += board[u][v];
            }
        }
    }
    return alive;
}

int main() {
    vector<vector<int>> board(H, vector<int>(W, 0));

    board[5][4] = 1;
    board[5][5] = 1;
    board[5][6] = 1;


    for (int t = 0; t <= MAX_STEPS; ++t) {
        print_board(board, t);
        usleep(100000);

        if (t == MAX_STEPS) {
            break;
        }

        vector<vector<int>> next(H, vector<int>(W, 0));
        for (int x = 0; x < H; ++x) {
            for (int y = 0; y < W; ++y) {
                int n = count_neighbors(board, x, y);
                if (board[x][y] == 1) {
                    if (n == 2 || n == 3) {
                        next[x][y] = 1;
                    } else {
                        next[x][y] = 0;
                    }
                } else {
                    if (n == 3) {
                        next[x][y] = 1;
                    } else {
                        next[x][y] = 0;
                    }
                }
            }
        }
        board = next;
    }

    return 0;
}