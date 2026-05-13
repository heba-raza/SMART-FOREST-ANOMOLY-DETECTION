#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;


const int MAX_NODES= 100;  
const int MAX_CHILDREN= 6; 

// Risk thresholds 
const float LOCAL_RISK_THRESHOLD    = 0.6f;
const float SPREAD_RATE_THRESHOLD   = 0.5f;
const float GLOBAL_RISK_THRESHOLD   = 2.0f;  // sum of zone risks

struct TreeNode {
    int    nodeID;              
    string name;                     
    string type;                     
    float  riskScore;           
    float  temperature;             
    float  smoke;                     
    float  humidity;               
    float  resourceLevel;             
    bool   isActive;                 
    bool   isAlert;                 
    string status;                   
    int    parentID;                 
    int    children[MAX_CHILDREN];    
    int    childCount;             
};

struct ForestTree {
    TreeNode nodes[MAX_NODES];   
    int      count;            
    int      rootID;            
    string   treeName;       
    string   treeType; };
int globalNodeID = 1;
// Time Complexity: O(1)
void initTree(ForestTree &tree, string name, string type) {
    tree.count    = 0;
    tree.rootID   = -1;
    tree.treeName = name;
    tree.treeType = type;
    cout << "[" << name << "] Initialized." << endl;}

TreeNode makeNode(string name, string type, int parentID = -1) {
    TreeNode n;
    n.nodeID        = globalNodeID++;
    n.name          = name;
    n.type          = type;
    n.riskScore     = 0.0f;
    n.temperature   = 25.0f;
    n.smoke         = 0.0f;
    n.humidity      = 60.0f;
    n.resourceLevel = 1.0f;
    n.isActive      = true;
    n.isAlert       = false;
    n.status        = "NORMAL";
    n.parentID      = parentID;
    n.childCount    = 0;
    for (int i = 0; i < MAX_CHILDREN; i++) n.children[i] = -1;
    return n;}
// Time Complexity: O(n)
int findNodeIndex(const ForestTree &tree, int nodeID) {
    for (int i = 0; i < tree.count; i++)
        if (tree.nodes[i].nodeID == nodeID) return i;
    return -1;
}

// Attaches new node as child of parentID node Time Complexity: O(n)
bool insertNode(ForestTree &tree, TreeNode newNode, int parentID) {
    if (tree.count >= MAX_NODES) {
        cout << "[" << tree.treeName << "] Tree is full!" << endl;
        return false;}

    // If tree is empty this becomes the root
    if (tree.count == 0) {
        newNode.parentID = -1;
        tree.nodes[tree.count++] = newNode;
        tree.rootID = newNode.nodeID;
        cout << "[" << tree.treeName << "] Root: " << newNode.name << endl;
        return true;}

    // find the parent node and attach
    int pIdx = findNodeIndex(tree, parentID);
    if (pIdx == -1) {
        cout << "[" << tree.treeName << "] Parent ID " << parentID << " not found!" << endl;
        return false;}

    if (tree.nodes[pIdx].childCount >= MAX_CHILDREN) {
        cout << "[" << tree.treeName << "] Parent node is full (max "
             << MAX_CHILDREN << " children)." << endl;
        return false;}

    // Link child to parent
    newNode.parentID = parentID;
    tree.nodes[pIdx].children[tree.nodes[pIdx].childCount++] = newNode.nodeID;
    tree.nodes[tree.count++] = newNode;

    cout << "[" << tree.treeName << "] Added: " << newNode.name
         << " under " << tree.nodes[pIdx].name << endl;
    return true;}


// Time Complexity: O(n)
void preOrder(const ForestTree &tree, int nodeID, int depth = 0) {
    int idx = findNodeIndex(tree, nodeID);
    if (idx == -1) return;

    const TreeNode &n = tree.nodes[idx];

  
    for (int i = 0; i < depth; i++) cout << "  ";
    cout << (depth == 0 ? "ROOT -> " : "|-- ")<<n.name<<"  [Risk:"<<fixed<<setprecision(2)<<n.riskScore<<" Status:" << n.status << "]" << endl;

    // Recurse for each child
    for (int i = 0; i < n.childCount; i++)
        preOrder(tree, n.children[i], depth + 1);}

// Time Complexity: O(n)
void postOrder(const ForestTree &tree, int nodeID, int depth = 0) {
    int idx = findNodeIndex(tree, nodeID);
    if (idx == -1) return;
    const TreeNode &n = tree.nodes[idx];
    for (int i = 0; i < n.childCount; i++)
        postOrder(tree, n.children[i], depth + 1);
    for (int i = 0; i < depth; i++) cout << "  ";
    cout << (depth == 0 ? "[ROOT] " : "[LEAF] ")
         << n.name
         << "  [Risk:" << fixed << setprecision(2) << n.riskScore
         << " Status:" << n.status << "]" << endl;
}
// Time Complexity: O(n)
void levelOrder(const ForestTree &tree) {
    if (tree.count == 0 || tree.rootID == -1) {
        cout << "[" << tree.treeName << "] Tree is empty." << endl;
        return;   }

    cout << "\n--- " << tree.treeName << " Level-Order Traversal ---" << endl;

    int queue[MAX_NODES];
    int front = 0, rear = 0;
    queue[rear++] = tree.rootID;

    int level = 0;
    int currLevelCount = 1;
    int nextLevelCount = 0;

    while (front < rear) {
        cout << "Level " << level << ": ";

        for (int l = 0; l < currLevelCount && front < rear; l++) {
            int nodeID = queue[front++];
            int idx    = findNodeIndex(tree, nodeID);
            if (idx == -1) continue;

            const TreeNode &n = tree.nodes[idx];
            cout << "[" << n.name << " R:"
                 << fixed << setprecision(1) << n.riskScore << "] ";

          
            for (int c = 0; c < n.childCount; c++) {
                queue[rear++] = n.children[c];
                nextLevelCount++;}}
        cout << endl;
        level++;
        currLevelCount = nextLevelCount;
        nextLevelCount = 0;}}

void displayTreeDetails(const ForestTree &tree) {
    cout << "\n=== " << tree.treeName
         << " (" << tree.treeType << ") ==="
         << "  Total nodes: " << tree.count << endl;

    cout<<left<<setw(6)<<"ID"<<setw(20)<<"Name"<<setw(12)<<"Risk"<<setw(10)<<"Temp"<<setw(10)<<"Smoke"<<setw(12)<<"Status"<<setw(8)<<"Alert"<<endl;
    cout<<string(78, '-') << endl;

    for (int i = 0; i < tree.count; i++) {
        const TreeNode &n = tree.nodes[i];
        cout<< left
            <<setw(6)<<n.nodeID
             <<setw(20)<<n.name;
        cout<<fixed<<setprecision(2);
        cout<<setw(12)<<n.riskScore<<setw(10)<< n.temperature<<setw(10)<< n.smoke<<setw(12)<< n.status<<setw(8)<< (n.isAlert ? "YES" : "no") << endl;}}


// ----- Decision Score (T7, T10, T11, T12) -----
// Score = 0.4*fire + 0.3*smoke + 0.3*temperature Time Complexity: O(1)
float calcDecisionScore(float temp, float smoke, float fireFactor = 0.0f) {
    float normTemp  = temp  / 100.0f;
    float normSmoke = smoke / 100.0f;
    float normFire  = fireFactor;   // already 0-1
    if (normTemp  > 1.0f) normTemp  = 1.0f;
    if (normSmoke > 1.0f) normSmoke = 1.0f;
    return 0.4f * normFire + 0.3f * normSmoke + 0.3f * normTemp;}

//(T3)
// TerrainRisk = (slope + dryness + density) / 3  Time Complexity: O(1)
float calcTerrainRisk(float slope, float dryness, float density) {
    return (slope + dryness + density) / 3.0f;}

//(T4) 
// WaterAvail = available / required Time Complexity: O(1)
float calcWaterAvailability(float available, float required) {
    if (required <= 0) return 1.0f;
    float ratio = available / required;
    return (ratio > 1.0f) ? 1.0f : ratio;}

// T6)
// Priority = risk * impact Time Complexity: O(1)
float calcResourcePriority(float risk, float impact) {
    return risk * impact;}

// (T9) 
// HumanRisk = movement * restricted_area_factor Time Complexity: O(1)
float calcHumanRisk(float movement, float restrictedFactor) {
    return movement * restrictedFactor;}

// Time Complexity: O(1)
void updateNodeStatus(TreeNode &n) {
    if      (n.riskScore >= 0.8f) { n.status = "EVACUATE"; n.isAlert = true;  }
    else if (n.riskScore >= 0.6f) { n.status = "DANGER";   n.isAlert = true;  }
    else if (n.riskScore >= 0.4f) { n.status = "WARNING";  n.isAlert = false; }
    else                          { n.status = "NORMAL";   n.isAlert = false; }}


//T1: Zone Hierarchy Tree Forest → Zones → Sub-Zones → Micro-Zones
void buildT1(ForestTree &T1) {
    initTree(T1, "T1-ZoneHierarchy", "STRUCTURAL");

    // Root: Entire Forest
    TreeNode root = makeNode("FOREST", "ZONE");
    insertNode(T1, root, -1);
    int forestID = root.nodeID;

    // Level 1: Main zones
    string zones[] = {"Zone-A", "Zone-B", "Zone-C", "Zone-D"};
    for (int i = 0; i < 4; i++) {
        TreeNode z = makeNode(zones[i], "ZONE");
        insertNode(T1, z, forestID);}

    // Level 2: Sub-zones under Zone-A (nodeID = 2)
    string subZones[] = {"Zone-A1", "Zone-A2", "Zone-A3"};
    for (int i = 0; i < 3; i++) {
        TreeNode sz = makeNode(subZones[i], "ZONE");
        insertNode(T1, sz, 2);}

    // Level 3: Micro-zones under Zone-A1 (nodeID = 6)
    string micro[] = {"Zone-A1-N", "Zone-A1-S"};
    for (int i = 0; i < 2; i++) {
        TreeNode mz = makeNode(micro[i], "ZONE");
        insertNode(T1, mz, 6);}}

// t2: Sub-Zone Decomposition Tree, each zone split into 4 compass directions
void buildT2(ForestTree &T2) {
    initTree(T2, "T2-SubZoneDecomp", "STRUCTURAL");

    TreeNode root = makeNode("Zone-3", "ZONE");
    insertNode(T2, root, -1);
    int rootID = root.nodeID;

    string dirs[] = {"Zone3-North", "Zone3-South", "Zone3-East", "Zone3-West"};
    for (int i = 0; i < 4; i++) {
        TreeNode d = makeNode(dirs[i], "ZONE");
        insertNode(T2, d, rootID);}}

//T3: Terrain Classification Tree, classifies terrain by risk level
void buildT3(ForestTree &T3) {
    initTree(T3, "T3-TerrainClass", "STRUCTURAL");

    TreeNode root = makeNode("ForestTerrain", "TERRAIN");
    insertNode(T3, root, -1);
    int rootID = root.nodeID;

    // Three terrain categories
    string terrains[]  = {"HighRisk-Terrain",  "MedRisk-Terrain",  "LowRisk-Terrain"};
    float  slopes[]    = {0.9f, 0.5f, 0.2f};
    float  dryness[]   = {0.8f, 0.5f, 0.2f};
    float  density[]   = {0.7f, 0.4f, 0.2f};

    for (int i = 0; i < 3; i++) {
        TreeNode t = makeNode(terrains[i], "TERRAIN");
        t.riskScore = calcTerrainRisk(slopes[i], dryness[i], density[i]);
        updateNodeStatus(t);
        insertNode(T3, t, rootID);}}

//T4: Water Resource Tree
void buildT4(ForestTree &T4) {
    initTree(T4, "T4-WaterResource", "RESOURCE");

    TreeNode root = makeNode("WaterSystem", "RESOURCE");
    insertNode(T4, root, -1);
    int rootID = root.nodeID;

    string   sources[]    = {"Lake-A",  "River-B", "Tank-C", "Well-D"};
    float    available[]  = {80.0f, 60.0f, 40.0f, 20.0f};
    float    required[]   = {100.0f, 100.0f, 100.0f, 100.0f};

    for (int i = 0; i < 4; i++) {
        TreeNode w = makeNode(sources[i], "RESOURCE");
        w.resourceLevel = calcWaterAvailability(available[i], required[i]);
        w.riskScore     = 1.0f - w.resourceLevel;  // low water = high risk
        updateNodeStatus(w);
        insertNode(T4, w, rootID);}}

// T5: Fire Control Resource Tree 
void buildT5(ForestTree &T5) {
    initTree(T5, "T5-FireControl", "RESOURCE");

    TreeNode root = makeNode("FireControlCenter", "RESOURCE");
    insertNode(T5, root, -1);
    int rootID = root.nodeID;

    string resources[] = {"FireTruck-1", "FireTruck-2", "AirUnit-1", "GroundTeam-1"};
    float  levels[]    = {1.0f, 0.7f, 0.5f, 0.9f};

    for (int i = 0; i < 4; i++) {
        TreeNode r = makeNode(resources[i], "RESOURCE");
        r.resourceLevel = levels[i];
        r.riskScore     = 1.0f - levels[i];
        updateNodeStatus(r);
        insertNode(T5, r, rootID);}}

//T6: Equipment Allocation Tree, priority = risk * impact
void buildT6(ForestTree &T6) {
    initTree(T6, "T6-EquipAlloc", "RESOURCE");

    TreeNode root = makeNode("AllocationCenter", "RESOURCE");
    insertNode(T6, root, -1);
    int rootID = root.nodeID;

    string zones[]    = {"Zone-A-Alloc", "Zone-B-Alloc", "Zone-C-Alloc"};
    float  risks[]    = {0.9f, 0.6f, 0.3f};
    float  impacts[]  = {0.8f, 0.7f, 0.5f};

    for (int i = 0; i < 3; i++) {
        TreeNode e = makeNode(zones[i], "RESOURCE");
        e.riskScore = calcResourcePriority(risks[i], impacts[i]);
        updateNodeStatus(e);
        insertNode(T6, e, rootID);}}

//T7: Fire Classification Tree, FireLevel = alpha*temp + beta*smoke
void buildT7(ForestTree &T7) {
    initTree(T7, "T7-FireClass", "INCIDENT");

    TreeNode root = makeNode("FireClassSystem", "INCIDENT");
    insertNode(T7, root, -1);
    int rootID = root.nodeID;

    // Fire levels
    string levels[]  = {"Level1-Low",   "Level2-Moderate", "Level3-High",
                        "Level4-Severe","Level5-Extreme"};
    float  temps[]   = {30.0f, 40.0f, 55.0f, 70.0f, 90.0f};
    float  smokes[]  = {10.0f, 30.0f, 55.0f, 75.0f, 95.0f};

    for (int i = 0; i < 5; i++) {
        TreeNode f = makeNode(levels[i], "INCIDENT");
        f.temperature = temps[i];
        f.smoke       = smokes[i];
        f.riskScore   = calcDecisionScore(temps[i], smokes[i], (float)i / 4.0f);
        updateNodeStatus(f);
        insertNode(T7, f, rootID);}}

// T8: Wildlife Activity Tree
void buildT8(ForestTree &T8) {
    initTree(T8, "T8-Wildlife", "INCIDENT");

    TreeNode root = makeNode("WildlifeSystem", "INCIDENT");
    insertNode(T8, root, -1);
    int rootID = root.nodeID;

    string animals[] = {"Bears",  "Deer",  "Birds", "Wolves"};
    float  movement[] = {0.8f, 0.4f, 0.9f, 0.6f};

    for (int i = 0; i < 4; i++) {
        TreeNode w = makeNode(animals[i], "INCIDENT");
        w.riskScore = movement[i] * 0.5f;  // wildlife risk = half of movement
        updateNodeStatus(w);
        insertNode(T8, w, rootID);}}

// T9: Human Activity Tree, HumanRisk = movement * restricted_factor
void buildT9(ForestTree &T9) {
    initTree(T9, "T9-HumanActivity", "INCIDENT");

    TreeNode root = makeNode("HumanMonitor", "INCIDENT");
    insertNode(T9, root, -1);
    int rootID = root.nodeID;

    string activities[] = {"Hiker-Group",  "Campers",  "Poachers", "Researchers"};
    float  movements[]  = {0.6f, 0.4f, 0.9f, 0.3f};
    float  restricted[] = {0.3f, 0.5f, 1.0f, 0.2f};

    for (int i = 0; i < 4; i++) {
        TreeNode h = makeNode(activities[i], "INCIDENT");
        h.riskScore = calcHumanRisk(movements[i], restricted[i]);
        updateNodeStatus(h);
        insertNode(T9, h, rootID);}}

// T10: Local Decision Tree, rule: If Risk > 0.6 -> Activate Local Response
void buildT10(ForestTree &T10) {
    initTree(T10, "T10-LocalDecision", "DECISION");

    TreeNode root = makeNode("LocalControl", "DECISION");
    insertNode(T10, root, -1);
    int rootID = root.nodeID;

    // Decisions for individual zones
    string zones[]  = {"Zone3-Local", "Zone4-Local", "Zone6-Local"};
    float  temps[]  = {60.0f, 45.0f, 30.0f};
    float  smokes[] = {80.0f, 50.0f, 20.0f};

    for (int i = 0; i < 3; i++) {
        TreeNode d = makeNode(zones[i], "DECISION");
        d.temperature = temps[i];
        d.smoke       = smokes[i];
        d.riskScore   = calcDecisionScore(temps[i], smokes[i],
                         temps[i] > 45.0f ? 0.8f : 0.2f);
        updateNodeStatus(d);
        insertNode(T10, d, rootID);}}

// t11: Regional Escalation Tree, spread condition: if FireSpreadRate > 0.5 -> Escalate
void buildT11(ForestTree &T11) {
    initTree(T11, "T11-RegionalEscalation", "DECISION");

    TreeNode root = makeNode("RegionalCommand", "DECISION");
    insertNode(T11, root, -1);
    int rootID = root.nodeID;

    string regions[]    = {"Region-North", "Region-South", "Region-East"};
    float  spreadRates[] = {0.7f, 0.4f, 0.8f};

    for (int i = 0; i < 3; i++) {
        TreeNode r = makeNode(regions[i], "DECISION");
        r.riskScore = spreadRates[i];

        if (spreadRates[i] > SPREAD_RATE_THRESHOLD) {
            r.status  = "ESCALATED";
            r.isAlert = true;
        } else {
            r.status  = "MONITORING";
            r.isAlert = false;
        }
        insertNode(T11, r, rootID);}}

//T12: Global Emergency Tree, Global condition: if SUM(zone risks) > threshold -> Global Alert
void buildT12(ForestTree &T12) {
    initTree(T12, "T12-GlobalEmergency", "DECISION");

    TreeNode root = makeNode("GlobalCommand", "DECISION");
    insertNode(T12, root, -1);
    int rootID = root.nodeID;

    // All affected zones feed into global decision
    string zones[]   = {"Zone3-Global","Zone4-Global","Zone5-Global","Zone6-Global"};
    float  zoneRisk[] = {0.85f, 0.65f, 0.45f, 0.70f};

    float totalRisk = 0.0f;
    for (int i = 0; i < 4; i++) {
        TreeNode z = makeNode(zones[i], "DECISION");
        z.riskScore = zoneRisk[i];
        updateNodeStatus(z);
        insertNode(T12, z, rootID);
        totalRisk += zoneRisk[i];
    }

    // Update root with global risk assessment
    int rootIdx = findNodeIndex(T12, rootID);
    if (rootIdx != -1) {
        T12.nodes[rootIdx].riskScore = totalRisk / 4.0f;
        if (totalRisk > GLOBAL_RISK_THRESHOLD) {
            T12.nodes[rootIdx].status  = "GLOBAL-ALERT";
            T12.nodes[rootIdx].isAlert = true;
            cout << "  *** GLOBAL EMERGENCY ACTIVATED ***" << endl;
            cout << "  Total zone risk sum = " << totalRisk
                 << " > threshold " << GLOBAL_RISK_THRESHOLD << endl;
        } else {
            T12.nodes[rootIdx].status = "MONITORING";}}}

//T10: Run Local Decision for a single zone 
//rule: If Risk > 0.6 -> Activate Local Response
//Time Complexity: O(1)
void runLocalDecision(float temp, float smoke, int zoneID) {
    cout << "\n--- T10: Local Decision for Zone " << zoneID << " ---" << endl;
    cout << "  Input: Temp=" << temp << "C  Smoke=" << smoke << endl;

    float fireFactor = (temp > 45.0f) ? 0.8f : 0.2f;
    float score = calcDecisionScore(temp, smoke, fireFactor);

    cout << "  Decision Score = " << fixed << setprecision(3) << score << endl;

    if (score>LOCAL_RISK_THRESHOLD) {
        cout << "  RESULT -> *** LOCAL RESPONSE ACTIVATED ***" << endl;
        cout << "            Deploy resources to Zone " << zoneID << endl;}
         else if (score > 0.4f) {
        cout << "  RESULT -> WARNING. Increase monitoring of Zone " << zoneID << endl;}
         else {
        cout << "  RESULT -> NORMAL. Continue routine monitoring." << endl;}}

// ----- T11: Check Regional Escalation -----
// If spread rate > 0.5 -> escalate to nearby zones
// Time Complexity: O(1)
void checkRegionalEscalation(float spreadRate, string regionName) {
    cout << "\n--- T11: Regional Escalation Check ---" << endl;
    cout << "  Region: " << regionName << "  SpreadRate: " << spreadRate << endl;

    if (spreadRate > SPREAD_RATE_THRESHOLD) {
        cout << "  RESULT -> *** ESCALATION TRIGGERED ***" << endl;
        cout << "            SpreadRate " << spreadRate
             << " > " << SPREAD_RATE_THRESHOLD << endl;
        cout << "            Alert all neighboring zones!" << endl;}
         else {
        cout << "  RESULT -> Spread rate is manageable. Local response sufficient." << endl;}}

//T12: Global Emergency Check 
//SUM of all zone risks compared to global threshold
//Time Complexity: O(n)
void checkGlobalEmergency(float zoneRisks[], int n) {
    cout << "\n--- T12: Global Emergency Check ---" << endl;

    float total = 0.0f;
    for (int i = 0; i < n; i++) {
        cout << "  Zone " << i+1 << " Risk: " << zoneRisks[i] << endl;
        total += zoneRisks[i];}

    cout << "  Total Risk Sum = " << fixed << setprecision(2) << total << endl;

    if (total > GLOBAL_RISK_THRESHOLD) {
        cout << "  RESULT -> *** GLOBAL EMERGENCY DECLARED ***" << endl;
        cout << "            All zones entering emergency protocol!" << endl;
        cout << "            Evacuate high-risk areas immediately!" << endl;}
         else {
        cout << "  RESULT -> Global risk is within manageable limits." << endl;}}

// Time Complexity: O(n)
void findAlertNodes(const ForestTree &tree) {
    cout << "\n--- Alert Nodes in " << tree.treeName << " ---" << endl;
    bool found = false;

    for (int i = 0; i < tree.count; i++) {
        if (tree.nodes[i].isAlert) {
            cout << "  [!] " << tree.nodes[i].name
                 << "  Risk:" << fixed << setprecision(2) << tree.nodes[i].riskScore
                 << "  Status:" << tree.nodes[i].status << endl;
            found = true;}}
    if (!found)
        cout << "  No alert nodes. All clear." << endl;}

// Time Complexity: O(n)
void updateNodeSensorData(ForestTree &tree, int nodeID,
                          float temp, float smoke) {
    int idx = findNodeIndex(tree, nodeID);
    if (idx == -1) {
        cout << "Node ID " << nodeID << " not found in " << tree.treeName << endl;
        return;    }

    TreeNode &n    = tree.nodes[idx];
    n.temperature  = temp;
    n.smoke        = smoke;
    float fire     = (temp > 45.0f) ? 0.8f : 0.2f;
    n.riskScore    = calcDecisionScore(temp, smoke, fire);
    updateNodeStatus(n);

    cout << "[" << tree.treeName << "] Node '" << n.name<<"' updated -> Temp:"<<temp<<" Smoke:"<<smoke<<" NewRisk:"<<fixed<<setprecision(2)<<n.riskScore<<" Status:"<<n.status<<endl;}

void showTreeMenu() {
    cout << "\n========================================" << endl;
    cout << "   TREE MODULE MENU" << endl;
    cout << "========================================" << endl;
    cout << " -- BUILD TREES --" << endl;
    cout << " 1. Build All 12 Trees" << endl;
    cout << " -- DISPLAY TREES --" << endl;
    cout << " 2. Display T1 (Zone Hierarchy)" << endl;
    cout << " 3. Display T2 (Sub-Zone Decomposition)" << endl;
    cout << " 4. Display T3 (Terrain Classification)" << endl;
    cout << " 5. Display T4 (Water Resources)" << endl;
    cout << " 6. Display T5 (Fire Control Resources)" << endl;
    cout << " 7. Display T6 (Equipment Allocation)" << endl;
    cout << " 8. Display T7 (Fire Classification)" << endl;
    cout << " 9. Display T8 (Wildlife Activity)" << endl;
    cout << "10. Display T9 (Human Activity)" << endl;
    cout << "11. Display T10 (Local Decision)" << endl;
    cout << "12. Display T11 (Regional Escalation)" << endl;
    cout << "13. Display T12 (Global Emergency)" << endl;
    cout << " -- TRAVERSALS --" << endl;
    cout << "14. Pre-Order Traversal (choose tree)" << endl;
    cout << "15. Post-Order Traversal (choose tree)" << endl;
    cout << "16. Level-Order Traversal (choose tree)" << endl;
    cout << " -- DECISION OPERATIONS --" << endl;
    cout << "17. Run Local Decision (T10)" << endl;
    cout << "18. Check Regional Escalation (T11)" << endl;
    cout << "19. Check Global Emergency (T12)" << endl;
    cout << "20. Find All Alert Nodes (choose tree)" << endl;
    cout << "21. Update Node Sensor Data" << endl;
    cout << "22. Compute Risk Score manually" << endl;
    cout << " 0. Back to Main Menu" << endl;
    cout << "========================================" << endl;
    cout << "Enter choice: ";}

void runTreeModule(int startChoice) {
ForestTree T1, T2, T3, T4, T5, T6;
ForestTree T7, T8, T9, T10, T11, T12;
bool built = false;

    ForestTree* trees[13] = {
        nullptr,
        &T1, &T2, &T3, &T4, &T5, &T6,
        &T7, &T8, &T9, &T10, &T11, &T12
    };

    // Agar bahar se directly koi option call ho raha hai toh pehle trees auto-build kar do
    if (startChoice != 0) {
        cout << "\n[Trees auto-built]\n";
        buildT1(T1);   buildT2(T2);   buildT3(T3);
        buildT4(T4);   buildT5(T5);   buildT6(T6);
        buildT7(T7);   buildT8(T8);   buildT9(T9);
        buildT10(T10); buildT11(T11); buildT12(T12);
        built = true;}

    int choice;

    do {
        if (startChoice != 0) {
            choice = startChoice;
            startChoice = 0;  }
             else {
            showTreeMenu();
            cin >> choice;}

        switch (choice) {
            case 1: {
                cout << "\n>>> Building all 12 trees...\n" << endl;
                buildT1(T1);   cout<<endl;
                buildT2(T2);   cout<<endl;
                buildT3(T3);   cout<<endl;
                buildT4(T4);   cout<<endl;
                buildT5(T5);   cout<<endl;
                buildT6(T6);   cout<<endl;
                buildT7(T7);   cout<<endl;
                buildT8(T8);   cout<<endl;
                buildT9(T9);   cout<<endl;
                buildT10(T10); cout<<endl;
                buildT11(T11); cout<<endl;
                buildT12(T12); cout<<endl;
                built = true;
                cout << "[SUCCESS] All 12 trees built!" << endl;
                break;}

            case 2: case 3: case 4:  case 5:  case 6:
            case 7: case 8: case 9:  case 10: case 11:
            case 12: case 13: {
                if (!built) { cout << "Build trees first (option 1).\n"; break; }
                int tIdx = choice - 1;
                displayTreeDetails(*trees[tIdx]);
                cout << "\nPre-Order view:\n";
                preOrder(*trees[tIdx], trees[tIdx]->rootID);
                break;}

            case 14: {
                if (!built) { cout << "Build trees first.\n"; break; }
                int t;
                cout << "Enter tree number (1-12): "; cin >> t;
                if (t < 1 || t > 12) { cout << "Invalid.\n"; break; }
                cout << "\n--- Pre-Order Traversal of " << trees[t]->treeName << " ---" << endl;
                preOrder(*trees[t], trees[t]->rootID);
                break;            }
            case 15: {
                if (!built) { cout << "Build trees first.\n"; break; }
                int t;
                cout << "Enter tree number (1-12): "; cin >> t;
                if (t < 1 || t > 12) { cout << "Invalid.\n"; break; }
                cout << "\n--- Post-Order Traversal of " << trees[t]->treeName << " ---" << endl;
                postOrder(*trees[t], trees[t]->rootID);
                break;}
            case 16: {
                if (!built) { cout << "Build trees first.\n"; break; }
                int t;
                cout << "Enter tree number (1-12): "; cin >> t;
                if (t < 1 || t > 12) { cout << "Invalid.\n"; break; }
                levelOrder(*trees[t]);
                break;}

            case 17: {
                if (!built) { cout << "Build trees first.\n"; break; }
                int zone; float temp, smoke;
                cout << "Zone ID: ";    cin >> zone;
                cout << "Temp(C): ";   cin >> temp;
                cout << "Smoke(0-100): "; cin >> smoke;
                runLocalDecision(temp, smoke, zone);
                break;  }
            case 18: {
                if (!built) { cout << "Build trees first.\n"; break; }
                float rate; string region;
                cout << "Region name: ";          cin >> region;
                cout << "Fire spread rate(0-1): "; cin >> rate;
                checkRegionalEscalation(rate, region);
                break;}
            case 19: {
                if (!built) { cout << "Build trees first.\n"; break; }
                int n;
                cout << "How many zones to check (max 10): "; cin >> n;
                if (n < 1 || n > 10) n = 4;
                float risks[10];
                for (int i = 0; i < n; i++) {
                    cout << "Zone " << i+1 << " risk (0.0-1.0): ";
                    cin >> risks[i];}
                checkGlobalEmergency(risks, n);
                break;}
            case 20: {
                if (!built) { cout << "Build trees first.\n"; break; }
                int t;
                cout << "Enter tree number (1-12): "; cin >> t;
                if (t < 1 || t > 12) { cout << "Invalid.\n"; break; }
                findAlertNodes(*trees[t]);
                break;}
            case 21: {
                if (!built) { cout << "Build trees first.\n"; break; }
                int t, nodeID; float temp, smoke;
                cout << "Tree number (1-12): "; cin >> t;
                if (t < 1 || t > 12) { cout << "Invalid.\n"; break; }
                cout << "Node ID to update: "; cin >> nodeID;
                cout << "New Temp(C): ";       cin >> temp;
                cout << "New Smoke: ";         cin >> smoke;
                updateNodeSensorData(*trees[t], nodeID, temp, smoke);
                break;}
            case 22: {
                float temp, smoke, fire;
                cout << "Enter Temp(C): ";       cin >> temp;
                cout << "Enter Smoke(0-100): ";  cin >> smoke;
                cout << "Enter Fire factor(0-1): "; cin >> fire;
                float score = calcDecisionScore(temp, smoke, fire);
                cout << "\nDecision Score = " << fixed << setprecision(3) << score << endl;
                if      (score > 0.8f) cout << "Status: EVACUATE" << endl;
                else if (score > 0.6f) cout << "Status: DANGER - Local Response Needed" << endl;
                else if (score > 0.4f) cout << "Status: WARNING - Increased Monitoring" << endl;
                else                   cout << "Status: NORMAL" << endl;
                break;}
            case 0:
                cout << "Returning to Main Menu..." << endl;
                break;
            default:
                cout << "Invalid choice. Try again." << endl;}}
                 while (choice != 0);}