#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;


const int MAX_ZONES    = 10;  
const int MAX_EDGES    = 50;   
const int INF          = 99999; 
const float FIRE_BLOCK_THRESHOLD = 0.8f; 

struct Zone {
    int    zoneID;        
    string name;         
    float  temperature;    
    float  smoke;        
    float  fireLevel;     
    bool   isBlocked; 
    bool   visited;       
    string status;};

struct Edge {
    int   fromZone;   
    int   toZone;     
    float distance;   
    float danger;       
    float cost;       
    bool  isBlocked;   };



//   G1 — ADJACENCY LIST GRAPH
struct AdjNode {
    int   toZone;  
    float distance; 
    float danger;   
    float cost;     
    bool  isBlocked; 
    AdjNode* next;  
};

struct AdjListGraph {
    Zone     zones[MAX_ZONES];     
    AdjNode* adjList[MAX_ZONES];   
    int      zoneCount;             
    string   name;                  
};

// G1: Initialize  Time Complexity: O(V)
void initAdjList(AdjListGraph &G) {
    G.zoneCount = 0;
    G.name      = "G1-AdjacencyList";
    for (int i = 0; i < MAX_ZONES; i++)
        G.adjList[i] = nullptr;
    cout << "[G1] Adjacency List Graph initialized." << endl;
}

// Time Complexity: O(1)
void addZoneAdjList(AdjListGraph &G, int id, string name,
                    float temp = 25.0f, float smoke = 0.0f) {
    if (id < 0 || id >= MAX_ZONES) {
        cout << "[G1] Invalid zone ID." << endl; return;
    }
    G.zones[id].zoneID      = id;
    G.zones[id].name        = name;
    G.zones[id].temperature = temp;
    G.zones[id].smoke       = smoke;
    G.zones[id].fireLevel   = 0.0f;
    G.zones[id].isBlocked   = false;
    G.zones[id].visited     = false;
    G.zones[id].status      = "SAFE";
    if (id >= G.zoneCount) G.zoneCount = id + 1;
    cout << "[G1] Zone " << id << " (" << name << ") added." << endl;
}


// Cost = distance + danger  (from project doc: Path Cost = Distance + Danger)
// Time Complexity: O(1)
void addEdgeAdjList(AdjListGraph &G, int from, int to,
                    float distance, float danger = 0.0f) {
    if (from < 0 || from >= G.zoneCount ||
        to   < 0 || to   >= G.zoneCount) {
        cout << "[G1] Invalid zone IDs for edge." << endl; return;    }

    AdjNode* newNode  = new AdjNode();
    newNode->toZone   = to;
    newNode->distance = distance;
    newNode->danger   = danger;
    newNode->cost     = distance + danger;
    newNode->isBlocked = false;
    newNode->next     = G.adjList[from];  // insert at head of list
    G.adjList[from]   = newNode;

    cout << "[G1] Edge: Zone" << from << " -> Zone" << to
         << "  Dist:" << distance << "  Danger:" << danger
         << "  Cost:" << newNode->cost << endl;
}


// Time Complexity: O(V + E)
void displayAdjList(const AdjListGraph &G) {
    cout << "\n--- G1: Adjacency List ---" << endl;
    for (int i = 0; i < G.zoneCount; i++) {
        cout << "Zone" << i << "(" << G.zones[i].name << ") -> ";
        AdjNode* curr = G.adjList[i];
        if (curr == nullptr) { cout << "NULL" << endl; continue; }
        while (curr != nullptr) {
            cout<<"[Zone" << curr->toZone<<" Cost:"<<curr->cost<<(curr->isBlocked ? " BLOCKED" : "")<<"] ";
            curr=curr->next;}
            cout<<endl;}}



// Used to simulate fire spreading outward ring by ring, time Complexity: O(V + E)
void bfsAdjList(AdjListGraph &G, int startZone) {
    if (startZone < 0 || startZone >= G.zoneCount) {
        cout << "[G1-BFS] Invalid start zone." << endl; return;}

    cout << "\n--- G1: BFS Fire Spread from Zone" << startZone
         << " (" << G.zones[startZone].name << ") ---" << endl;
    cout << "BFS visits zones level by level (ring by ring from fire origin)" << endl;

    for (int i = 0; i < G.zoneCount; i++)
        G.zones[i].visited = false;

    int queue[MAX_ZONES];
    int front = 0, rear = 0;
    int level[MAX_ZONES] = {0};

    G.zones[startZone].visited = true;
    queue[rear++] = startZone;

    cout << "\nLevel 0 (Fire Origin): Zone" << startZone<<" ("<<G.zones[startZone].name<<")"<<endl;

    while (front < rear) {
    int curr = queue[front++];

        AdjNode* edge = G.adjList[curr];
        while (edge != nullptr) {
        int next = edge->toZone;

    if (!G.zones[next].visited && !edge->isBlocked) {
                G.zones[next].visited=true;
                level[next]=level[curr] + 1;
                queue[rear++]=next;

cout<<"Level "<<level[next]<<" (Spread): Zone"<<next<<" ("<<G.zones[next].name << ")"<<"  via Zone" <<
 curr<<"  PathCost:" << edge->cost << endl;}
            edge=edge->next;}}

    cout << "\nBFS complete. Total zones reachable: " << rear << endl;}


// Used to explore one possible fire spread direction deeply, time Complexity: O(V + E)
void dfsHelper(AdjListGraph &G, int curr, int depth) {
    G.zones[curr].visited = true;

    for (int i = 0; i < depth; i++) cout << "  ";
    cout << "|-- Zone" << curr
         << " (" << G.zones[curr].name << ")"
         << "  [Depth:" << depth << "]" << endl;

    AdjNode* edge = G.adjList[curr];
    while (edge != nullptr) {
        int next = edge->toZone;
        if (!G.zones[next].visited && !edge->isBlocked)
            dfsHelper(G, next, depth + 1);
        edge = edge->next;}}

void dfsAdjList(AdjListGraph &G, int startZone) {
    if (startZone < 0 || startZone >= G.zoneCount) {
        cout << "[G1-DFS] Invalid start zone." << endl; return;}

    cout << "\n--- G1: DFS Deep Path Analysis from Zone" << startZone
         << " (" << G.zones[startZone].name << ") ---" << endl;
    cout << "DFS follows one path as deep as possible (exploring one fire direction)" << endl;

    for (int i = 0; i < G.zoneCount; i++)
        G.zones[i].visited = false;

    dfsHelper(G, startZone, 0);
    cout << "\nDFS complete." << endl;
}


// Fire-Aware Cost = Distance * (1 + FireLevel), time complexity: O(E) — scans all edges from a zone
void updateFireCostAdjList(AdjListGraph &G, int zoneID, float fireLevel) {
    if (zoneID < 0 || zoneID >= G.zoneCount) return;

    cout << "\n--- G1: Fire-Aware Cost Update for Zone" << zoneID << " ---" << endl;
    cout << "Formula: NewCost = Distance * (1 + FireLevel)" << endl;

    G.zones[zoneID].fireLevel = fireLevel;

    for (int i = 0; i < G.zoneCount; i++) {
        AdjNode* edge = G.adjList[i];
        while (edge != nullptr) {
            if (edge->toZone==zoneID) {
                float oldCost=edge->cost;
                edge->danger=fireLevel * 10.0f; 
                edge->cost=edge->distance * (1.0f + fireLevel);

                if (fireLevel >= FIRE_BLOCK_THRESHOLD) {
                    edge->isBlocked = true;
                    cout<<"  Zone"<<i<<" -> Zone"<<zoneID<<"  BLOCKED (fire="<<fireLevel << ")"<<endl;}
                else {
                    cout<< "  Zone" << i << " -> Zone" << zoneID<<"  OldCost:"<<oldCost<<"  NewCost:"<<edge->cost<<endl;}}
            edge = edge->next;}}}

// G1: Find shortest safe path (simple version), uses modified Dijkstra-like approach with arrays
// Finds lowest-cost path from source to destination
// Time Complexity: O(V^2)
void findSafePathAdjList(AdjListGraph &G, int src, int dst) {
    if (src < 0 || src >= G.zoneCount ||
        dst < 0 || dst >= G.zoneCount) {
        cout << "[G1] Invalid source/destination." << endl; return;}

    cout << "\n--- G1: Finding Safest Path from Zone"
         << src << " to Zone" << dst << " ---" << endl;

    float  dist[MAX_ZONES];
    int    prev[MAX_ZONES];
    bool   visited[MAX_ZONES];

    for (int i = 0; i < G.zoneCount; i++) {
        dist[i]    = INF;
        prev[i]    = -1;
        visited[i] = false;}
    dist[src] = 0;

    for (int iter = 0; iter < G.zoneCount; iter++) {
        int u = -1;
        for (int i = 0; i < G.zoneCount; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;

        AdjNode* edge = G.adjList[u];
        while (edge != nullptr) {
            int v = edge->toZone;
            if (!edge->isBlocked && dist[u] + edge->cost < dist[v]) {
                dist[v] = dist[u] + edge->cost;
                prev[v] = u;}
            edge = edge->next;}}

    if (dist[dst] == INF) {
        cout << "  No safe path found from Zone" << src
             << " to Zone" << dst << "!" << endl;
        cout << "  All routes may be blocked by fire." << endl;
        return;}

    // Reconstruct path
    int path[MAX_ZONES], pLen = 0;
    for (int v = dst; v != -1; v = prev[v])
        path[pLen++] = v;

    cout << "  Safest Path: ";
    for (int i = pLen - 1; i >= 0; i--) {
        cout << "Zone" << path[i];
        if (i > 0) cout << " -> ";
    }
    cout << endl;
    cout << "  Total Cost: " << dist[dst] << endl;}

// Time Complexity: O(E)
void blockRouteAdjList(AdjListGraph &G, int from, int to, bool block) {
    AdjNode* edge = G.adjList[from];
    while (edge != nullptr) {
        if (edge->toZone == to) {
            edge->isBlocked = block;
            cout << "[G1] Route Zone" << from << " -> Zone" << to
                 << (block ? " BLOCKED" : " UNBLOCKED") << endl;
            return;}
        edge = edge->next;}
    cout << "[G1] Route Zone" << from << " -> Zone" << to << " not found." << endl;}


void clearAdjList(AdjListGraph &G) {
    for (int i = 0; i < MAX_ZONES; i++) {
        AdjNode* curr = G.adjList[i];
        while (curr != nullptr) {
            AdjNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        G.adjList[i] = nullptr;
    }
    G.zoneCount = 0;}


//   G2 — ADJACENCY MATRIX GRAPH, best for dense graphs 


struct AdjMatrixGraph {
    Zone  zones[MAX_ZONES];                  
    float matrix[MAX_ZONES][MAX_ZONES];       
    bool  blocked[MAX_ZONES][MAX_ZONES];     
    int   zoneCount;                          
    string name;                           };

// Time Complexity: O(V^2)
void initAdjMatrix(AdjMatrixGraph &G) {
    G.zoneCount = 0;
    G.name      = "G2-AdjacencyMatrix";

    // Initialize all cells to INF no connection and not blocked
    for (int i = 0; i < MAX_ZONES; i++)
        for (int j = 0; j < MAX_ZONES; j++) {
            G.matrix[i][j]  = (i == j) ? 0 : INF;
            G.blocked[i][j] = false;}

    cout << "[G2] Adjacency Matrix Graph initialized." << endl;}


// Time Complexity: O(1)
void addZoneAdjMatrix(AdjMatrixGraph &G, int id, string name,
                      float temp = 25.0f, float smoke = 0.0f) {
    if (id < 0 || id >= MAX_ZONES) {
        cout << "[G2] Invalid zone ID." << endl; return;
    }
    G.zones[id].zoneID      = id;
    G.zones[id].name        = name;
    G.zones[id].temperature = temp;
    G.zones[id].smoke       = smoke;
    G.zones[id].fireLevel   = 0.0f;
    G.zones[id].isBlocked   = false;
    G.zones[id].visited     = false;
    G.zones[id].status      = "SAFE";
    if (id >= G.zoneCount) G.zoneCount = id + 1;
    cout << "[G2] Zone " << id << " (" << name << ") added." << endl;}

// Cost = distance + danger , Time Complexity: O(1)
void addEdgeAdjMatrix(AdjMatrixGraph &G, int from, int to,
                      float distance, float danger = 0.0f) {
    if (from < 0 || from >= G.zoneCount ||
        to   < 0 || to   >= G.zoneCount) {
        cout << "[G2] Invalid zone IDs." << endl; return;}
    float cost              = distance + danger;
    G.matrix[from][to]      = cost;
    G.blocked[from][to]     = false;

    cout << "[G2] Edge: Zone" << from << " -> Zone" << to
         << "  Cost:" << cost << endl;}

// Time Complexity: O(V^2)
void displayAdjMatrix(const AdjMatrixGraph &G) {
    cout << "\n--- G2: Adjacency Matrix (0=self, 99999=no path) ---" << endl;
    cout << setw(8) << " ";
    for (int i = 0; i < G.zoneCount; i++)
        cout << setw(8) << "Z" + to_string(i);
    cout << endl;
    cout << string(8 + G.zoneCount * 8, '-') << endl;

    for (int i = 0; i < G.zoneCount; i++) {
        cout << setw(6) << "Z" + to_string(i) + " |";
        for (int j = 0; j < G.zoneCount; j++) {
            if (G.blocked[i][j])
                cout << setw(8) << "BLK";
            else if ((int)G.matrix[i][j] == INF)
                cout << setw(8) << "-";
            else {
                cout << fixed << setprecision(1);
                cout << setw(8) << G.matrix[i][j];}}cout << endl;}}

// Time Complexity: O(V^2) — checking full row for each zone
void bfsAdjMatrix(AdjMatrixGraph &G, int startZone) {
    if (startZone < 0 || startZone >= G.zoneCount) {
        cout << "[G2-BFS] Invalid start zone." << endl; return;
    }

    cout << "\n--- G2: BFS Fire Spread from Zone" << startZone
         << " (" << G.zones[startZone].name << ") ---" << endl;

    for (int i = 0; i < G.zoneCount; i++)
        G.zones[i].visited = false;

    int queue[MAX_ZONES];
    int level[MAX_ZONES] = {0};
    int front = 0, rear  = 0;

    G.zones[startZone].visited = true;
    queue[rear++] = startZone;

    cout << "Level 0 (Fire Origin): Zone" << startZone
         << " (" << G.zones[startZone].name << ")" << endl;

    while (front < rear) {
        int curr = queue[front++];

        for (int next = 0; next < G.zoneCount; next++) {
            if (!G.zones[next].visited        &&
                G.matrix[curr][next] != INF   &&
                G.matrix[curr][next] != 0     &&
                !G.blocked[curr][next]) {

                G.zones[next].visited = true;
                level[next]           = level[curr] + 1;
                queue[rear++]         = next;

                cout << "Level " << level[next]
                     << " (Spread): Zone" << next
                     << " (" << G.zones[next].name << ")"
                     << "  via Zone" << curr
                     << "  Cost:" << G.matrix[curr][next] << endl;}}}
    cout << "\nBFS complete. Zones reached: " << rear << endl;}


// Time Complexity: O(V^2)
void dfsHelperMatrix(AdjMatrixGraph &G, int curr, int depth) {
    G.zones[curr].visited = true;
    for (int i = 0; i < depth; i++) cout << "  ";
    cout << "|-- Zone" << curr
         << " (" << G.zones[curr].name << ")"
         << "  [Depth:" << depth << "]" << endl;

    for (int next = 0; next < G.zoneCount; next++) {
        if (!G.zones[next].visited      &&
            G.matrix[curr][next] != INF &&
            G.matrix[curr][next] != 0   &&
            !G.blocked[curr][next])
            dfsHelperMatrix(G, next, depth + 1);}}

void dfsAdjMatrix(AdjMatrixGraph &G, int startZone) {
    if (startZone < 0 || startZone >= G.zoneCount) {
        cout << "[G2-DFS] Invalid start zone." << endl; return;}

    cout << "\n--- G2: DFS Deep Path Analysis from Zone" << startZone
         << " (" << G.zones[startZone].name << ") ---" << endl;

    for (int i = 0; i < G.zoneCount; i++)
        G.zones[i].visited = false;

    dfsHelperMatrix(G, startZone, 0);
    cout << "\nDFS complete." << endl;}

// UpdatedCost = Distance * (1 + FireLevel)
// Time Complexity: O(V)
void updateFireCostMatrix(AdjMatrixGraph &G, int zoneID, float fireLevel) {
    if (zoneID < 0 || zoneID >= G.zoneCount) return;

    cout << "\n--- G2: Fire-Aware Cost Update for Zone" << zoneID << " ---" << endl;
    G.zones[zoneID].fireLevel = fireLevel;

    for (int i = 0; i < G.zoneCount; i++) {
        if (G.matrix[i][zoneID] != INF && G.matrix[i][zoneID] != 0) {
            float oldCost         = G.matrix[i][zoneID];
            float distance        = oldCost / (1.0f + G.zones[zoneID].fireLevel + 0.001f);
            G.matrix[i][zoneID]   = distance * (1.0f + fireLevel);

            if (fireLevel >= FIRE_BLOCK_THRESHOLD) {
                G.blocked[i][zoneID] = true;
                cout << "  Zone" << i << " -> Zone" << zoneID << " BLOCKED!" << endl;
            } else {
                cout << "  Zone" << i << " -> Zone" << zoneID
                     << "  OldCost:" << oldCost
                     << "  NewCost:" << G.matrix[i][zoneID] << endl;}}}}

//G2: Find shortest safe path, time complexity: O(V^2)
void findSafePathMatrix(AdjMatrixGraph &G, int src, int dst) {
    if (src < 0 || src >= G.zoneCount ||
        dst < 0 || dst >= G.zoneCount) {
        cout << "[G2] Invalid source/destination." << endl; return;}

    cout << "\n--- G2: Safest Path from Zone" << src
         << " to Zone" << dst << " ---" << endl;

    float dist[MAX_ZONES];
    int   prev[MAX_ZONES];
    bool  visited[MAX_ZONES];

    for (int i = 0; i < G.zoneCount; i++) {
        dist[i]    = INF;
        prev[i]    = -1;
        visited[i] = false;}
    dist[src] = 0;

    for (int iter = 0; iter < G.zoneCount; iter++) {
        int u = -1;
        for (int i = 0; i < G.zoneCount; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;

        for (int v = 0; v < G.zoneCount; v++) {
            if (!visited[v]               &&
                !G.blocked[u][v]          &&
                G.matrix[u][v] != INF     &&
                G.matrix[u][v] != 0       &&
                dist[u] + G.matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + G.matrix[u][v];
                prev[v] = u;}}}

    if (dist[dst] == INF) {
        cout << "  No safe path found! All routes may be blocked." << endl;
        return;}

    int path[MAX_ZONES], pLen = 0;
    for (int v = dst; v != -1; v = prev[v])
        path[pLen++] = v;

    cout << "  Safest Path: ";
    for (int i = pLen - 1; i >= 0; i--) {
        cout << "Zone" << path[i];
        if (i > 0) cout << " -> ";}
    cout << "\n  Total Cost: " << dist[dst] << endl;}

// Time Complexity: O(1)
void blockRouteMatrix(AdjMatrixGraph &G, int from, int to, bool block) {
    if (from < 0 || from >= G.zoneCount ||
        to   < 0 || to   >= G.zoneCount) {
        cout << "[G2] Invalid zones." << endl; return;    }
    G.blocked[from][to] = block;
    cout << "[G2] Route Zone" << from << " -> Zone" << to
         << (block ? " BLOCKED" : " UNBLOCKED") << endl;}



void loadDefaultGraph(AdjListGraph &G1, AdjMatrixGraph &G2) {
    cout << "\n>>> Loading Default Forest Graph (6 zones)...\n" << endl;
    addZoneAdjList(G1, 0, "Entry-Zone",   25.0f,  0.0f);
    addZoneAdjList(G1, 1, "North-Zone",   27.0f,  5.0f);
    addZoneAdjList(G1, 2, "East-Zone",    28.0f,  8.0f);
    addZoneAdjList(G1, 3, "Fire-Origin",  65.0f, 85.0f);
    addZoneAdjList(G1, 4, "South-Zone",   45.0f, 40.0f);
    addZoneAdjList(G1, 5, "West-Zone",    30.0f, 15.0f);
    addEdgeAdjList(G1, 0, 1, 5.0f, 0.0f);  
    addEdgeAdjList(G1, 1, 0, 5.0f, 0.0f);
    addEdgeAdjList(G1, 1, 2, 4.0f, 1.0f);
    addEdgeAdjList(G1, 2, 1, 4.0f, 1.0f);
    addEdgeAdjList(G1, 0, 3, 6.0f, 3.0f); 
    addEdgeAdjList(G1, 3, 0, 6.0f, 3.0f);
    addEdgeAdjList(G1, 1, 3, 3.0f, 5.0f);
    addEdgeAdjList(G1, 3, 1, 3.0f, 5.0f);
    addEdgeAdjList(G1, 3, 4, 4.0f, 8.0f); 
    addEdgeAdjList(G1, 4, 3, 4.0f, 8.0f);
    addEdgeAdjList(G1, 4, 5, 5.0f, 2.0f); 
    addEdgeAdjList(G1, 5, 4, 5.0f, 2.0f);
    addEdgeAdjList(G1, 0, 5, 7.0f, 1.0f); 
    addEdgeAdjList(G1, 5, 0, 7.0f, 1.0f);

    cout << "\n--- G1 loaded with 6 zones and 14 edges ---\n" << endl;

    addZoneAdjMatrix(G2, 0, "Entry-Zone",   25.0f,  0.0f);
    addZoneAdjMatrix(G2, 1, "North-Zone",   27.0f,  5.0f);
    addZoneAdjMatrix(G2, 2, "East-Zone",    28.0f,  8.0f);
    addZoneAdjMatrix(G2, 3, "Fire-Origin",  65.0f, 85.0f);
    addZoneAdjMatrix(G2, 4, "South-Zone",   45.0f, 40.0f);
    addZoneAdjMatrix(G2, 5, "West-Zone",    30.0f, 15.0f);

    addEdgeAdjMatrix(G2, 0, 1, 5.0f, 0.0f);
    addEdgeAdjMatrix(G2, 1, 0, 5.0f, 0.0f);
    addEdgeAdjMatrix(G2, 1, 2, 4.0f, 1.0f);
    addEdgeAdjMatrix(G2, 2, 1, 4.0f, 1.0f);
    addEdgeAdjMatrix(G2, 0, 3, 6.0f, 3.0f);
    addEdgeAdjMatrix(G2, 3, 0, 6.0f, 3.0f);
    addEdgeAdjMatrix(G2, 1, 3, 3.0f, 5.0f);
    addEdgeAdjMatrix(G2, 3, 1, 3.0f, 5.0f);
    addEdgeAdjMatrix(G2, 3, 4, 4.0f, 8.0f);
    addEdgeAdjMatrix(G2, 4, 3, 4.0f, 8.0f);
    addEdgeAdjMatrix(G2, 4, 5, 5.0f, 2.0f);
    addEdgeAdjMatrix(G2, 5, 4, 5.0f, 2.0f);
    addEdgeAdjMatrix(G2, 0, 5, 7.0f, 1.0f);
    addEdgeAdjMatrix(G2, 5, 0, 7.0f, 1.0f);

    cout << "\n--- G2 loaded with 6 zones and 14 edges ---" << endl;}

void showGraphMenu() {
    cout << "\n========================================" << endl;
    cout << "   GRAPH MODULE MENU" << endl;
    cout << "========================================" << endl;
    cout << " -- SETUP --" << endl;
    cout << " 1. Load Default Forest Graph (G1 + G2)" << endl;
    cout << " 2. Add Custom Zone (G1)" << endl;
    cout << " 3. Add Custom Zone (G2)" << endl;
    cout << " 4. Add Custom Edge (G1)" << endl;
    cout << " 5. Add Custom Edge (G2)" << endl;
    cout << " -- DISPLAY --" << endl;
    cout << " 6. Display Adjacency List (G1)" << endl;
    cout << " 7. Display Adjacency Matrix (G2)" << endl;
    cout << " -- TRAVERSALS --" << endl;
    cout << " 8. BFS Fire Spread (G1 - Adj List)" << endl;
    cout << " 9. DFS Deep Analysis (G1 - Adj List)" << endl;
    cout << "10. BFS Fire Spread (G2 - Adj Matrix)" << endl;
    cout << "11. DFS Deep Analysis (G2 - Adj Matrix)" << endl;
    cout << " -- PATH OPERATIONS --" << endl;
    cout << "12. Find Safest Path (G1)" << endl;
    cout << "13. Find Safest Path (G2)" << endl;
    cout << "14. Update Fire Cost (G1)" << endl;
    cout << "15. Update Fire Cost (G2)" << endl;
    cout << "16. Block a Route (G1)" << endl;
    cout << "17. Block a Route (G2)" << endl;
    cout << "18. Unblock a Route (G1)" << endl;
    cout << "19. Unblock a Route (G2)" << endl;
    cout << " 0. Back to Main Menu" << endl;
    cout << "========================================" << endl;
    cout << "Enter choice: ";
}

void runGraphModule(int startChoice) {

    AdjListGraph   G1;
    AdjMatrixGraph G2;
    bool loaded = false;

    // Auto-initialize both graphs
    initAdjList(G1);
    initAdjMatrix(G2);

    // Agar bahar se directly koi option call ho raha hai toh pehle default graph load kar do
    if (startChoice != 0) {
        loadDefaultGraph(G1, G2);
        loaded = true;
        cout << "\n[Graph auto-loaded with default zones]\n";}

    int choice;

    do {
        // Agar startChoice diya gaya hai toh seedha woh use karo warna normal menu dikhaao
        if (startChoice != 0) {
            choice = startChoice;
            startChoice = 0; 
        } else {
            showGraphMenu();
            cin >> choice; }

        switch (choice) {

            case 1: {
                loadDefaultGraph(G1, G2);
                loaded = true;
                break;
            }
            case 2: {
                int id; string name; float temp, smoke;
                cout << "Zone ID (0-9): "; cin >> id;
                cout << "Zone name: ";     cin >> name;
                cout << "Temp(C): ";       cin >> temp;
                cout << "Smoke: ";         cin >> smoke;
                addZoneAdjList(G1, id, name, temp, smoke);
                if (id >= G1.zoneCount) G1.zoneCount = id + 1;
                loaded = true;
                break;}

            case 3: {
                int id; string name; float temp, smoke;
                cout << "Zone ID (0-9): "; cin >> id;
                cout << "Zone name: ";     cin >> name;
                cout << "Temp(C): ";       cin >> temp;
                cout << "Smoke: ";         cin >> smoke;
                addZoneAdjMatrix(G2, id, name, temp, smoke);
                loaded = true;
                break;}

            case 4: {
                int from, to; float dist, danger;
                cout << "From Zone ID: ";  cin >> from;
                cout << "To Zone ID: ";    cin >> to;
                cout << "Distance: ";      cin >> dist;
                cout << "Danger(0-10): ";  cin >> danger;
                addEdgeAdjList(G1, from, to, dist, danger);
                break;}

            case 5: {
                int from, to; float dist, danger;
                cout << "From Zone ID: ";  cin >> from;
                cout << "To Zone ID: ";    cin >> to;
                cout << "Distance: ";      cin >> dist;
                cout << "Danger(0-10): ";  cin >> danger;
                addEdgeAdjMatrix(G2, from, to, dist, danger);
                break;}

            case 6: {
                if (!loaded) { cout << "Load graph first (option 1).\n"; break; }
                displayAdjList(G1);
                break;}
            case 7: {
                if (!loaded) { cout << "Load graph first (option 1).\n"; break; }
                displayAdjMatrix(G2);
                break;}
            case 8: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int start;
                cout << "Start Zone ID for BFS: "; cin >> start;
                bfsAdjList(G1, start);
                break;}
            case 9: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int start;
                cout << "Start Zone ID for DFS: "; cin >> start;
                dfsAdjList(G1, start);
                break;}
            case 10: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int start;
                cout << "Start Zone ID for BFS: "; cin >> start;
                bfsAdjMatrix(G2, start);
                break;}
            case 11: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int start;
                cout << "Start Zone ID for DFS: "; cin >> start;
                dfsAdjMatrix(G2, start);
                break;}
            case 12: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int src, dst;
                cout << "Source Zone: ";      cin >> src;
                cout << "Destination Zone: "; cin >> dst;
                findSafePathAdjList(G1, src, dst);
                break;}
            case 13: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int src, dst;
                cout << "Source Zone: ";      cin >> src;
                cout << "Destination Zone: "; cin >> dst;
                findSafePathMatrix(G2, src, dst);
                break;}
            case 14: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int zone; float fire;
                cout << "Zone ID to update fire level: "; cin >> zone;
                cout << "Fire level (0.0 - 1.0): ";       cin >> fire;
                updateFireCostAdjList(G1, zone, fire);
                break;}
            case 15: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int zone; float fire;
                cout << "Zone ID to update fire level: "; cin >> zone;
                cout << "Fire level (0.0 - 1.0): ";       cin >> fire;
                updateFireCostMatrix(G2, zone, fire);
                break;
            }
            case 16: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int from, to;
                cout << "Block From Zone: "; cin >> from;
                cout << "Block To Zone: ";   cin >> to;
                blockRouteAdjList(G1, from, to, true);
                break;
            }
            case 17: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int from, to;
                cout << "Block From Zone: "; cin >> from;
                cout << "Block To Zone: ";   cin >> to;
                blockRouteMatrix(G2, from, to, true);
                break;
            }
            case 18: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int from, to;
                cout << "Unblock From Zone: "; cin >> from;
                cout << "Unblock To Zone: ";   cin >> to;
                blockRouteAdjList(G1, from, to, false);
                break;
            }
            case 19: {
                if (!loaded) { cout << "Load graph first.\n"; break; }
                int from, to;
                cout << "Unblock From Zone: "; cin >> from;
                cout << "Unblock To Zone: ";   cin >> to;
                blockRouteMatrix(G2, from, to, false);
                break;}
            case 0:
                clearAdjList(G1);
                cout << "Returning to Main Menu..." << endl;
                break;
            default:
                cout << "Invalid choice. Try again." << endl;}}
                 while (choice != 0);}