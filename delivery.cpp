#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

const int INF = 1e7;
const int LATE_PENALTY = 10000; // Large constant to prioritize deadlines

struct Order {
    string name;
    int deadline;
};

int main() {
    cout << "==========================================" << endl;
    cout << "  SMART DELIVERY OPTIMIZER v3.0 (PENALTY) " << endl;
    cout << "==========================================" << endl;

    int n, e;
    cout << "Enter total number of locations (Restaurant + Customers): "; 
    if (!(cin >> n)) return 0;
    cout << "Enter number of road connections: "; cin >> e;

    vector<vector<int>> dist(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) dist[i][i] = 0;

    cout << "Enter road details (u v weight):" << endl;
    for (int i = 0; i < e; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u < n && v < n) dist[u][v] = dist[v][u] = w;
    }

    vector<Order> orderInfo(n);
    for (int i = 1; i < n; i++) {
        cout << "\nOrder Name for Node " << i << ": ";
        cin.ignore();
        getline(cin, orderInfo[i].name);
        cout << "Deadline (mins): "; cin >> orderInfo[i].deadline;
    }

    // 1. FLOYD-WARSHALL (Pre-calculate all-pairs shortest paths)
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    cout << "\n[TSP LOG] Evaluating all route sequences with Penalty Logic..." << endl;
    
    vector<int> nodes;
    for (int i = 1; i < n; i++) nodes.push_back(i);

    long long minScore = 2e18; // Very large value for comparison
    int bestTime = INF;
    vector<int> bestRoute;
    int trial = 1;

    // 2. TSP with JOB SEQUENCING (Penalty Logic)
    do {
        int currentTime = 0;
        int prev = 0;
        int lateCount = 0;

        for (int node : nodes) {
            currentTime += dist[prev][node];
            if (currentTime > orderInfo[node].deadline) {
                lateCount++;
            }
            prev = node;
        }

        // Formula: Score = (Lateness * Penalty) + Total Distance
        long long currentScore = (long long)lateCount * LATE_PENALTY + currentTime;

        cout << "Trial #" << trial << ": 0";
        for(int node : nodes) cout << "->" << node;
        cout << " | Time: " << currentTime << "m | Late: " << lateCount;

        if (currentScore < minScore) {
            minScore = currentScore;
            bestRoute = nodes;
            bestTime = currentTime;
            cout << " <--- NEW BEST (Better Deadline/Distance Balance)";
        }
        cout << endl;
        trial++;
    } while (next_permutation(nodes.begin(), nodes.end()));

    // 3. FINAL OUTPUT
    cout << "\n==========================================" << endl;
    cout << "      FINAL OPTIMIZED DELIVERY PATH       " << endl;
    cout << "==========================================" << endl;
    cout << "START: Restaurant (Node 0)" << endl;

    int totalTime = 0;
    int prevNode = 0;
    int totalLate = 0;

    for (int node : bestRoute) {
        totalTime += dist[prevNode][node];
        bool isLate = (totalTime > orderInfo[node].deadline);
        if (isLate) totalLate++;

        cout << " -> " << left << setw(15) << orderInfo[node].name 
             << " [ETA: " << setw(2) << totalTime << " m] "
             << (isLate ? "LATE ❌" : "ON-TIME ✅") << " (Deadline: " << orderInfo[node].deadline << "m)" << endl;
        prevNode = node;
    }
    
    cout << "------------------------------------------" << endl;
    cout << "TOTAL TRAVEL TIME: " << totalTime << " minutes" << endl;
    cout << "TOTAL LATE ORDERS: " << totalLate << endl;
    
    if(totalLate > 0) {
        cout << "NOTE: Some orders are late due to physical road distance constraints." << endl;
    }

    return 0;
}