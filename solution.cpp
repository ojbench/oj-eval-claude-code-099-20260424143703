#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<int>> grid(m, vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    int max_fish = 0;
    vector<pair<int, int>> directions = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    vector<vector<bool>> visited(m, vector<bool>(n, false));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (!visited[i][j] && grid[i][j] > 0) {
                // BFS to explore this connected component
                queue<pair<int, int>> q;
                q.push({i, j});
                visited[i][j] = true;
                int current_fish = grid[i][j];

                while (!q.empty()) {
                    auto [x, y] = q.front();
                    q.pop();

                    for (auto [dx, dy] : directions) {
                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                            !visited[nx][ny] && grid[nx][ny] > 0) {
                            visited[nx][ny] = true;
                            current_fish += grid[nx][ny];
                            q.push({nx, ny});
                        }
                    }
                }

                max_fish = max(max_fish, current_fish);
            }
        }
    }

    cout << max_fish << endl;
    return 0;
}