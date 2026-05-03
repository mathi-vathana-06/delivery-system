#include <bits/stdc++.h>
using namespace std;

// ---------------- JOB SEQUENCING ----------------
struct Job {
    char id;
    int deadline;
    int profit;
    int locationIndex; // index in distance matrix
};

bool cmp(Job a, Job b) {
    return a.profit > b.profit;
}

// ---------------- TSP USING DP ----------------
const int INF = 1e9;
int n; // number of vertices (depot + selected jobs)
vector<vector<int>> dist; 
vector<vector<int>> dp;
vector<vector<int>> parent; // to reconstruct path

int tsp(int mask, int pos) {
    if (mask == (1 << n) - 1) return dist[pos][0]; // return to depot
    if (dp[mask][pos] != -1) return dp[mask][pos];

    int ans = INF, bestCity = -1;
    for (int city = 0; city < n; city++) {
        if (!(mask & (1 << city))) {
            int newCost = dist[pos][city] + tsp(mask | (1 << city), city);
            if (newCost < ans) {
                ans = newCost;
                bestCity = city;
            }
        }
    }
    parent[mask][pos] = bestCity;
    return dp[mask][pos] = ans;
}

vector<int> getPath() {
    vector<int> path;
    int mask = 1, pos = 0;
    path.push_back(0); // start at depot
    while (true) {
        int nextCity = parent[mask][pos];
        if (nextCity == -1) break;
        path.push_back(nextCity);
        mask |= (1 << nextCity);
        pos = nextCity;
    }
    path.push_back(0); // return to depot
    return path;
}

// ---------------- MAIN ----------------
int main() {
    int jobCount;
    cout << "Enter number of jobs (deliveries): ";
    cin >> jobCount;

    vector<Job> jobs(jobCount);
    cout << "Enter job details (id deadline profit locationIndex):\n";
    for (int i = 0; i < jobCount; i++) {
        cin >> jobs[i].id >> jobs[i].deadline >> jobs[i].profit >> jobs[i].locationIndex;
    }

    int size;
    cout << "Enter number of vertices (including depot): ";
    cin >> size;

    vector<vector<int>> fullDist(size, vector<int>(size, INF));
    for (int i = 0; i < size; i++) fullDist[i][i] = 0;

    cout << "Enter number of edges: ";
    int edges;
    cin >> edges;

    cout << "Enter distances (u v w):\n";
    for (int i = 0; i < edges; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        fullDist[u][v] = min(fullDist[u][v], w);
        fullDist[v][u] = min(fullDist[v][u], w); // enforce symmetry
    }

    // Step 1: Job Sequencing (for profit calculation)
    sort(jobs.begin(), jobs.end(), cmp);
    int maxDeadline = 0;
    for (auto &j : jobs) maxDeadline = max(maxDeadline, j.deadline);

    vector<int> slot(maxDeadline, -1);
    vector<Job> selectedJobs;

    for (int i = 0; i < jobs.size(); i++) {
        for (int j = min(maxDeadline, jobs[i].deadline) - 1; j >= 0; j--) {
            if (slot[j] == -1) {
                slot[j] = i;
                selectedJobs.push_back(jobs[i]);
                break;
            }
        }
    }

    cout << "\nScheduled jobs for max profit: ";
    int totalProfit = 0;
    for (auto &j : selectedJobs) {
        cout << j.id << " ";
        totalProfit += j.profit;
    }
    cout << "\nTotal Profit: " << totalProfit << endl;

    // Step 2: Build reduced matrix (depot + selected jobs only)
    n = selectedJobs.size() + 1;
    dist.assign(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) dist[i][i] = 0;

    for (int i = 0; i < n; i++) {
        int origI = (i == 0 ? 0 : selectedJobs[i-1].locationIndex);
        for (int j = 0; j < n; j++) {
            int origJ = (j == 0 ? 0 : selectedJobs[j-1].locationIndex);
            dist[i][j] = fullDist[origI][origJ];
        }
    }

    dp.assign(1 << n, vector<int>(n, -1));
    parent.assign(1 << n, vector<int>(n, -1));

    int minCost = tsp(1, 0);
    cout << "Minimum route cost visiting selected deliveries: " << minCost << endl;

    // Step 3: Print path
    vector<int> path = getPath();
    cout << "Optimal delivery path (indices in reduced matrix): ";
    for (int i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i != path.size() - 1) cout << " -> ";
    }
    cout << endl;

    return 0;
}