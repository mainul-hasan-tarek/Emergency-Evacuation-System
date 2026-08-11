#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

// ======================================================
// DATA STRUCTURES
// ======================================================

struct Edge {
    int to;
    int distance;
};

struct Location {
    string name;
    bool blocked;
    bool exitPoint;
};

struct Result {
    vector<int> path;
    int distance;
    int nodesExplored;
};

// ======================================================
// CAMPUS DATA
// ======================================================

const int N = 8;

Location locations[N] = {
    {"Main Gate", false, true},
    {"CSE Building", false, false},
    {"Library", false, false},
    {"Cafeteria", false, false},
    {"Auditorium", false, false},
    {"Emergency Exit", false, true},
    {"North Gate", false, true},
    {"Parking Area", false, false}
};

vector<Edge> graph[N];

// ======================================================
// ADD ROAD
// ======================================================

void addRoad(int a, int b, int distance) {
    graph[a].push_back({b, distance});
    graph[b].push_back({a, distance});
}

// ======================================================
// CREATE CAMPUS
// ======================================================

void createCampus() {

    // Main Gate - CSE
    addRoad(0, 1, 60);

    // CSE - Library
    addRoad(1, 2, 80);

    // CSE - Cafeteria
    addRoad(1, 3, 60);

    // CSE - Auditorium
    addRoad(1, 4, 50);

    // Cafeteria - Emergency Exit
    addRoad(3, 5, 80);

    // Library - North Gate
    addRoad(2, 6, 100);

    // Auditorium - Parking
    addRoad(4, 7, 120);

    // Parking - Emergency Exit
    addRoad(7, 5, 70);

    // Main Gate - Parking
    addRoad(0, 7, 150);
}

// ======================================================
// DISPLAY LOCATIONS
// ======================================================

void showLocations() {

    cout << "\nAvailable Locations:\n";

    for (int i = 0; i < N; i++) {

        cout << i + 1 << ". "
             << locations[i].name;

        if (locations[i].exitPoint)
            cout << " [EXIT]";

        if (locations[i].blocked)
            cout << " [BLOCKED]";

        cout << endl;
    }
}

// ======================================================
// DISPLAY CAMPUS MAP
// ======================================================

void showMap() {

    cout << "\n";
    cout << "=============================================\n";
    cout << "              CAMPUS MAP\n";
    cout << "=============================================\n\n";

    cout << "                    [North Gate]\n";
    cout << "                         |\n";
    cout << "                       100m\n";
    cout << "                         |\n";
    cout << "                     [Library]\n";
    cout << "                         |\n";
    cout << "                        80m\n";
    cout << "                         |\n";

    cout << "[Main Gate] --60m-- [CSE Building] --60m-- [Cafeteria]\n";
    cout << "    |                    |                    |\n";
    cout << "    |                   50m                  80m\n";
    cout << "    |                    |                    |\n";
    cout << "   150m             [Auditorium]      [Emergency Exit]\n";
    cout << "    |                    |\n";
    cout << "    |                  120m\n";
    cout << "    |                    |\n";
    cout << "    +--------------- [Parking Area]\n";
    cout << "                         |\n";
    cout << "                        70m\n";
    cout << "                         |\n";
    cout << "                 [Emergency Exit]\n\n";

    cout << "=============================================\n";
    cout << "Note: Blocked locations are ignored by the\n";
    cout << "      evacuation algorithms.\n";
    cout << "=============================================\n";
}

// ======================================================
// RESET BLOCKED LOCATIONS
// ======================================================

void resetBlocks() {

    for (int i = 0; i < N; i++)
        locations[i].blocked = false;
}

// ======================================================
// BLOCK LOCATIONS
// ======================================================

void blockLocations() {

    int number;

    showLocations();

    cout << "\nEnter number of location to block.\n";
    cout << "Enter 0 when finished.\n";

    while (true) {

        cout << "Block location: ";
        cin >> number;

        if (number == 0)
            break;

        if (number < 1 || number > N) {
            cout << "Invalid location.\n";
            continue;
        }

        locations[number - 1].blocked = true;

        cout << locations[number - 1].name
             << " is now BLOCKED.\n";
    }
}

// ======================================================
// DIJKSTRA
// SHORTEST DISTANCE
// ======================================================

Result dijkstra(int start) {

    Result result;
    result.distance = INT_MAX;
    result.nodesExplored = 0;

    vector<int> dist(N, INT_MAX);
    vector<int> parent(N, -1);
    vector<bool> visited(N, false);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    dist[start] = 0;

    pq.push({0, start});

    int bestExit = -1;

    while (!pq.empty()) {

        int currentDistance = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        if (visited[u])
            continue;

        visited[u] = true;
        result.nodesExplored++;

        // If this is a safe exit,
        // it is the nearest exit.
        if (locations[u].exitPoint &&
            !locations[u].blocked) {

            bestExit = u;
            break;
        }

        for (Edge edge : graph[u]) {

            int v = edge.to;

            // Do not enter blocked locations
            if (locations[v].blocked)
                continue;

            int newDistance =
                currentDistance + edge.distance;

            if (newDistance < dist[v]) {

                dist[v] = newDistance;
                parent[v] = u;

                pq.push({newDistance, v});
            }
        }
    }

    // No exit found
    if (bestExit == -1)
        return result;

    // Reconstruct path
    int current = bestExit;

    while (current != -1) {

        result.path.push_back(current);
        current = parent[current];
    }

    reverse(result.path.begin(), result.path.end());

    result.distance = dist[bestExit];

    return result;
}

// ======================================================
// BFS
// FEWEST NUMBER OF STEPS
// ======================================================

Result bfs(int start) {

    Result result;
    result.distance = INT_MAX;
    result.nodesExplored = 0;

    vector<bool> visited(N, false);
    vector<int> parent(N, -1);
    vector<int> distance(N, 0);

    queue<int> q;

    q.push(start);
    visited[start] = true;

    int bestExit = -1;

    while (!q.empty()) {

        int u = q.front();
        q.pop();

        result.nodesExplored++;

        // First reachable exit
        if (locations[u].exitPoint &&
            !locations[u].blocked) {

            bestExit = u;
            break;
        }

        for (Edge edge : graph[u]) {

            int v = edge.to;

            if (locations[v].blocked)
                continue;

            if (!visited[v]) {

                visited[v] = true;
                parent[v] = u;
                distance[v] = distance[u] + 1;

                q.push(v);
            }
        }
    }

    if (bestExit == -1)
        return result;

    // Reconstruct path
    int current = bestExit;

    while (current != -1) {

        result.path.push_back(current);
        current = parent[current];
    }

    reverse(result.path.begin(), result.path.end());

    // Calculate actual distance
    int totalDistance = 0;

    for (int i = 0;
         i < (int)result.path.size() - 1;
         i++) {

        int a = result.path[i];
        int b = result.path[i + 1];

        for (Edge edge : graph[a]) {

            if (edge.to == b) {
                totalDistance += edge.distance;
                break;
            }
        }
    }

    result.distance = totalDistance;

    return result;
}

// ======================================================
// DFS
// CHECK IF ANY SAFE EXIT CAN BE REACHED
// ======================================================

bool dfs(int start) {

    vector<bool> visited(N, false);

    stack<int> st;

    st.push(start);

    visited[start] = true;

    int nodesExplored = 0;

    while (!st.empty()) {

        int u = st.top();
        st.pop();

        nodesExplored++;

        if (locations[u].exitPoint &&
            !locations[u].blocked) {

            cout << "\nSAFE EXIT IS REACHABLE.\n";
            cout << "DFS explored "
                 << nodesExplored
                 << " locations.\n";

            return true;
        }

        for (Edge edge : graph[u]) {

            int v = edge.to;

            if (locations[v].blocked)
                continue;

            if (!visited[v]) {

                visited[v] = true;
                st.push(v);
            }
        }
    }

    cout << "\nWARNING: No safe exit is reachable.\n";
    cout << "DFS explored "
         << nodesExplored
         << " locations.\n";

    return false;
}

// ======================================================
// DISPLAY RESULT
// ======================================================

void displayResult(Result result,
                   string algorithm) {

    cout << "\n";
    cout << "=============================================\n";
    cout << "          EVACUATION RESULT\n";
    cout << "=============================================\n";

    cout << "Algorithm: "
         << algorithm << endl;

    if (result.path.empty()) {

        cout << "\nSTATUS: NO ROUTE AVAILABLE\n";
        cout << "All available exits are blocked or unreachable.\n";

        cout << "=============================================\n";

        return;
    }

    cout << "\nSTATUS: ROUTE AVAILABLE\n";

    cout << "Total Distance: "
         << result.distance
         << " meters\n";

    cout << "Number of Steps: "
         << result.path.size() - 1
         << endl;

    cout << "Nodes Explored: "
         << result.nodesExplored
         << endl;

    cout << "\nRecommended Route:\n\n";

    for (int i = 0;
         i < (int)result.path.size();
         i++) {

        cout << locations[result.path[i]].name;

        if (locations[result.path[i]].exitPoint)
            cout << " [SAFE EXIT]";

        if (i != (int)result.path.size() - 1)
            cout << " -> ";
    }

    cout << "\n";

    cout << "=============================================\n";
}

// ======================================================
// EMERGENCY ANNOUNCEMENT
// ======================================================

void announcement(Result result,
                   string emergencyLocation) {

    if (result.path.empty()) {

        cout << "\nCRITICAL WARNING!\n";
        cout << "No evacuation route is available.\n";

        return;
    }

    cout << "\n";
    cout << "=============================================\n";
    cout << "       EMERGENCY SOUND BOX MESSAGE\n";
    cout << "=============================================\n";

    cout << "\nATTENTION EVERYONE!\n";

    cout << "\nAn emergency has been reported at "
         << emergencyLocation << ".\n";

    cout << "\nPlease remain calm and evacuate immediately.\n";

    cout << "\nFollow this route:\n";

    for (int i = 0;
         i < (int)result.path.size();
         i++) {

        cout << locations[result.path[i]].name;

        if (locations[result.path[i]].exitPoint)
            cout << " [SAFE EXIT]";

        if (i != (int)result.path.size() - 1)
            cout << " -> ";
    }

    cout << "\n\nTotal evacuation distance: "
         << result.distance
         << " meters.\n";

    cout << "\nPlease follow security instructions.\n";

    cout << "=============================================\n";
}

// ======================================================
// COMPARE BFS AND DIJKSTRA
// ======================================================

void compareAlgorithms(int start) {

    cout << "\n";
    cout << "=============================================\n";
    cout << "          BFS vs DIJKSTRA\n";
    cout << "=============================================\n";

    Result bfsResult = bfs(start);
    Result dijkstraResult = dijkstra(start);

    cout << "\nBFS:\n";

    if (!bfsResult.path.empty()) {

        cout << "Route: ";

        for (int node : bfsResult.path)
            cout << locations[node].name << " -> ";

        cout << "SAFE EXIT\n";

        cout << "Steps: "
             << bfsResult.path.size() - 1
             << endl;

        cout << "Distance: "
             << bfsResult.distance
             << " meters\n";
    }
    else {

        cout << "No route available.\n";
    }

    cout << "\nDijkstra:\n";

    if (!dijkstraResult.path.empty()) {

        cout << "Route: ";

        for (int node : dijkstraResult.path)
            cout << locations[node].name << " -> ";

        cout << "SAFE EXIT\n";

        cout << "Steps: "
             << dijkstraResult.path.size() - 1
             << endl;

        cout << "Distance: "
             << dijkstraResult.distance
             << " meters\n";
    }
    else {

        cout << "No route available.\n";
    }

    cout << "\n---------------------------------------------\n";

    if (!bfsResult.path.empty() &&
        !dijkstraResult.path.empty()) {

        if (dijkstraResult.distance <
            bfsResult.distance) {

            cout << "Dijkstra found a shorter route.\n";
            cout << "For distance-based evacuation,\n";
            cout << "Dijkstra is preferred.\n";
        }
        else {

            cout << "Both algorithms found the same distance.\n";
        }
    }

    cout << "=============================================\n";
}

// ======================================================
// START EMERGENCY
// ======================================================

void startEmergency() {

    resetBlocks();

    int emergencyType;
    int locationChoice;

    cout << "\n";
    cout << "=============================================\n";
    cout << "       EMERGENCY RESPONSE STARTED\n";
    cout << "=============================================\n";

    cout << "\nSelect Emergency Type:\n";
    cout << "1. Fire\n";
    cout << "2. Gas Leak\n";
    cout << "3. Building Hazard\n";
    cout << "4. Structural Damage\n";
    cout << "5. Other\n";

    cout << "\nEnter choice: ";
    cin >> emergencyType;

    cout << "\nSelect Emergency Location:\n";

    showLocations();

    cout << "\nEnter location number: ";
    cin >> locationChoice;

    if (locationChoice < 1 ||
        locationChoice > N) {

        cout << "Invalid location.\n";
        return;
    }

    int start = locationChoice - 1;

    cout << "\nEmergency Location: "
         << locations[start].name
         << endl;

    // --------------------------------------------------
    // Block dangerous areas
    // --------------------------------------------------

    cout << "\nNow mark dangerous/blocked areas.\n";

    blockLocations();

    // Emergency location cannot be blocked
    if (locations[start].blocked) {

        cout << "\nERROR:\n";
        cout << "The emergency location itself is blocked.\n";
        cout << "Please select a valid starting location.\n";

        return;
    }

    // --------------------------------------------------
    // Algorithm menu
    // --------------------------------------------------

    int algorithm;

    cout << "\nSelect Algorithm:\n";
    cout << "1. Dijkstra - Shortest Distance\n";
    cout << "2. BFS - Fewest Steps\n";
    cout << "3. DFS - Connectivity Check\n";
    cout << "4. Compare BFS vs Dijkstra\n";

    cout << "\nEnter choice: ";
    cin >> algorithm;

    // --------------------------------------------------
    // Dijkstra
    // --------------------------------------------------

    if (algorithm == 1) {

        Result result = dijkstra(start);

        displayResult(result, "Dijkstra");

        announcement(result,
                     locations[start].name);
    }

    // --------------------------------------------------
    // BFS
    // --------------------------------------------------

    else if (algorithm == 2) {

        Result result = bfs(start);

        displayResult(result, "BFS");

        announcement(result,
                     locations[start].name);
    }

    // --------------------------------------------------
    // DFS
    // --------------------------------------------------

    else if (algorithm == 3) {

        cout << "\nRunning DFS connectivity analysis...\n";

        dfs(start);
    }

    // --------------------------------------------------
    // Comparison
    // --------------------------------------------------

    else if (algorithm == 4) {

        compareAlgorithms(start);
    }

    else {

        cout << "Invalid algorithm choice.\n";
    }
}

// ======================================================
// MAIN
// ======================================================

int main() {

    createCampus();

    int choice;

    while (true) {

        cout << "\n\n";
        cout << "=============================================\n";
        cout << "     CAMPUS EMERGENCY EVACUATION SYSTEM\n";
        cout << "          SECURITY OFFICER PANEL\n";
        cout << "=============================================\n";

        cout << "\n1. Start Emergency Response";
        cout << "\n2. View Campus Map";
        cout << "\n3. View Locations";
        cout << "\n4. Reset Blocked Areas";
        cout << "\n5. Exit";

        cout << "\n\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {

            startEmergency();
        }

        else if (choice == 2) {

            showMap();
        }

        else if (choice == 3) {

            showLocations();
        }

        else if (choice == 4) {

            resetBlocks();

            cout << "\nAll locations are now available.\n";
        }

        else if (choice == 5) {

            cout << "\nEmergency system closed.\n";
            break;
        }

        else {

            cout << "\nInvalid choice.\n";
        }
    }

    return 0;
}