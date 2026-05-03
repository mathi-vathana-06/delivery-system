#include <bits/stdc++.h>
using namespace std;

// ---------------- JOB SEQUENCING ----------------
struct Job {
    int orderId;
    string customerLocation; // changed from customerName
    int deadline;
    int profit;
    int locationIndex; // index in distance matrix
};

// Sort jobs by deadline ascending (earliest deadline first)
bool cmp(Job a, Job b) {
    return a.deadline < b.deadline;
}

// ---------------- TSP USING DP ----------------
const int INF = 1e9;
int n; // number of vertices (depot + selected jobs)
vector<vector<int>> dist; 
vector<vector<int>> dp; //stores minimum cost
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
    for (int i = 0; i < jobCount; i++) {
        cout << "\n--- Details for Delivery at Node " << i+1 << " ---\n";
        cout << "Order ID: ";
        cin >> jobs[i].orderId;
        cout << "Customer Location: ";   // changed prompt
        cin >> jobs[i].customerLocation;
        cout << "Deadline (mins): ";
        cin >> jobs[i].deadline;
        cout << "Expected Profit: ";
        cin >> jobs[i].profit;
        cout << "Location Index: ";
        cin >> jobs[i].locationIndex;
    }

    int size;
    cout << "\nEnter number of vertices (including depot): ";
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

    // Step 1: Job Sequencing (by deadline)
    sort(jobs.begin(), jobs.end(), cmp);
    cout <<"\n============================================\n";
    cout << "\nScheduled jobs by earliest deadline:\n";
    cout <<"\n=============================================\n";
    int totalProfit = 0;
    vector<Job> selectedJobs;
    for (auto &j : jobs) {
        cout << "Order ID: " << j.orderId 
             << ", Location: " << j.customerLocation 
             << ", Deadline: " << j.deadline 
             << ", Profit: " << j.profit 
             << ", Index: " << j.locationIndex << endl;
        selectedJobs.push_back(j);
        totalProfit += j.profit;
    }
    cout << "Total Profit: " << totalProfit << endl;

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
    cout << "\nMinimum route cost visiting selected deliveries: " << minCost << endl;

    // Step 3: Print path with original vertex numbers
    vector<int> path = getPath();
    cout <<"\n===================================================\n";
    cout << "\nOptimal delivery path (original vertices):\n ";
    cout <<"\n===================================================\n";
    for (int i = 0; i < path.size(); i++) {
        int orig = (path[i] == 0 ? 0 : selectedJobs[path[i]-1].locationIndex);
        cout << orig;
        if (i != path.size() - 1) cout << " -> ";
    }
    cout << endl;

    // Step 4: Delivery status check
    cout <<"\n============================\n";
    cout << "\nDelivery status:\n";
    cout <<"\n============================\n";
    int currentTime = 0;
    for (int i = 1; i < path.size(); i++) {
        int prevOrig = (path[i-1] == 0 ? 0 : selectedJobs[path[i-1]-1].locationIndex);
        int currOrig = (path[i] == 0 ? 0 : selectedJobs[path[i]-1].locationIndex);
        currentTime += fullDist[prevOrig][currOrig];

        if (path[i] != 0) { // skip depot
            Job j = selectedJobs[path[i]-1];
            cout << "Order ID: " << j.orderId 
                 << ", Location: " << j.customerLocation 
                 << ", Deadline: " << j.deadline 
                 << ", Arrival Time: " << currentTime 
                 << " -> " << (currentTime <= j.deadline ? "On-time" : "Delayed") 
                 << endl;
        }
    }

    return 0;
}