#include <bits/stdc++.h>
using namespace std;

class Solver {
    public:
    void findUtil(int N, vector<vector<int>> &adjMatrix, vector<int> &currPath, int curr, int currDis, vector<int> &bestPath, int &minDis, vector<bool> &visited) {
        if(curr == N) {
            currDis += adjMatrix[currPath[curr - 1]][currPath[0]];
            if(currDis < minDis) {
                bestPath = currPath;
                minDis = currDis;
            }
            return;
        }
        for(int i = 0; i < N; i++) {
            if(!visited[i]) {
                visited[i] = true;
                currPath[curr] = i;
                int currDis2 = adjMatrix[currPath[curr - 1]][i];
                findUtil(N, adjMatrix, currPath, curr + 1, currDis + currDis2, bestPath, minDis, visited);
                currPath[curr] = -1;
                visited[i] = false;
            }
        }
    }
    vector<int> findOptimalPath(int N, vector<vector<int>> adjMatrix, int start) {
        vector<int> bestPath(N, -1), currPath(N, -1);
        currPath[0] = start;
        int minDis = INT_MAX;
        int currDis = 0;
        int curr = 1;
        vector<bool> visited(N, false);
        visited[start] = true;
        findUtil(N, adjMatrix, currPath, curr, currDis, bestPath, minDis, visited);
        return bestPath;
    }
};

class CityMap {
    public:
    int N;
    vector<vector<int>> adjMatrix;
    CityMap(int N, vector<vector<int>> edges) {
        this -> N = N;
        adjMatrix = vector<vector<int>>(N, vector<int>(N, INT_MAX));
        for(int i = 0; i < N; i++) {
            adjMatrix[i][i] = 0;
        }
        for(vector<int> edge : edges) {
            int u = edge[0], v = edge[1], wt = edge[2];
            adjMatrix[u][v] = wt;
        }
    }
    vector<int> solve() {
        Solver obj;
        mt19937 mt(time(NULL));
        int start = mt();
        start = abs(start)%N;
        // cout << "start: " << start << endl; // for debugging
        return obj.findOptimalPath(N, adjMatrix, start);
    }
    void print() {
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main () {
    mt19937 mt(time(NULL)); // generating random numbers for experimentation
    int N = 5; // number of stops
    vector<vector<int>> edges;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if(i == j) continue;
            int dist = mt();
            dist = abs(dist)%101; // converting to a number between 1 to 100
            vector<int> edge = {i, j, dist};
            edges.push_back(edge);
        }
    }
    CityMap myCityMap(N, edges);
    // myCityMap.print(); // for debugging
    vector<int> solution = myCityMap.solve();
    for(int i = 0; i < N; i++) {
        cout << solution[i] << " ";
    }
    cout << endl;
    return 0;
}