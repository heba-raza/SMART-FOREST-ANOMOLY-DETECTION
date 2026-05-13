#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct SubsystemStatus
{
    string name;           
    int activeTasks;// how many tasks currently active
    int capacity;// max safe handling capacity
    float lastExecTime;    
    int errorCount;         
    bool overloaded; // true if load too high
    bool bottleneck; // true if slowest/critical module
    string health; // HEALTHY or WARNING or CRITICAL
};

struct SystemMonitor
{
    SubsystemStatus arrays;
    SubsystemStatus linkedList;
    SubsystemStatus queues;
    SubsystemStatus trees;
    SubsystemStatus graphs;
    SubsystemStatus hashing;
};
// Time Complexity: O(1) 
void initializeSubsystem(SubsystemStatus &s, string moduleName, int tasks,int cap, float execTime, int errors)
{
        s.name = moduleName;
        s.activeTasks = tasks;
        s.capacity = cap;
        s.lastExecTime = execTime;
        s.errorCount = errors;
        s.overloaded = false;
        s.bottleneck = false;
        s.health = "HEALTHY";
}

void initMonitor(SystemMonitor &monitor)
{
    initializeSubsystem(monitor.arrays,     "Arrays",       8,  20, 1.20f, 0);
    initializeSubsystem(monitor.linkedList, "Linked Lists", 6,  15, 1.80f, 0);
    initializeSubsystem(monitor.queues,     "Queues",      14,  20, 2.10f, 1);
    initializeSubsystem(monitor.trees,      "Trees",        5,  12, 2.60f, 0);
    initializeSubsystem(monitor.graphs,     "Graphs",      16,  18, 4.90f, 1);
    initializeSubsystem(monitor.hashing,    "Hash Table",   4,  15, 0.90f, 0);

    cout << "[Monitoring] System monitoring module initialized.\n";
}

// this is a helper function to compute load ratio for a subsystem
float computeLoadRatio(const SubsystemStatus &s)
{
    if (s.capacity == 0) return 0.0f;
    return static_cast<float>(s.activeTasks) / s.capacity;
}

void updateSubsystemHealth(SubsystemStatus &s)// Time Complexity: O(1)
{
    float load = computeLoadRatio(s);

    s.overloaded = false;// reset overload flag
    s.bottleneck = false;

        if (load >= 1.0f || s.errorCount >= 3)
        {
            s.health = "CRITICAL";
            s.overloaded = true;
        }
        else if (load >= 0.70f || s.errorCount > 0 || s.lastExecTime > 4.0f)
        {
            s.health = "WARNING";
        }
        else
        {
            s.health = "HEALTHY";
        }
}
// Time Complexity: O(1) ye  update krta he all 6 subsystems with fixed operations
void refreshSystemHealth(SystemMonitor &monitor)
{
    updateSubsystemHealth(monitor.arrays);
    updateSubsystemHealth(monitor.linkedList);
    updateSubsystemHealth(monitor.queues);
    updateSubsystemHealth(monitor.trees);
    updateSubsystemHealth(monitor.graphs);
    updateSubsystemHealth(monitor.hashing);
}

// Time Complexity: O(1)
//displays fixed 6 subsystems with formatted output
void displayOneSubsystem(const SubsystemStatus &s)
{
    cout << left
         << setw(15) << s.name
         << setw(12) << s.activeTasks
         << setw(12) << s.capacity
         << setw(12) << fixed << setprecision(2) << computeLoadRatio(s)
         << setw(14) << s.lastExecTime
         << setw(10) << s.errorCount
         << setw(12) << s.health
         << setw(10) << (s.overloaded ? "YES" : "NO")
         << setw(10) << (s.bottleneck ? "YES" : "NO")
         << endl;
}

void displayAllSubsystems(const SystemMonitor &monitor)
{
    cout << "\n================================================================================================\n";
    cout << left
         << setw(15) << "Module"
         << setw(12) << "Tasks"
         << setw(12) << "Capacity"
         << setw(12) << "Load"
         << setw(14) << "ExecTime(ms)"
         << setw(10) << "Errors"
         << setw(12) << "Health"
         << setw(10) << "Overload"
         << setw(10) << "Bottle"
         << endl;
    cout << "================================================================================================\n";

    displayOneSubsystem(monitor.arrays);
    displayOneSubsystem(monitor.linkedList);
    displayOneSubsystem(monitor.queues);
    displayOneSubsystem(monitor.trees);
    displayOneSubsystem(monitor.graphs);
    displayOneSubsystem(monitor.hashing);
}


//1.monitor system load
// Time Complexity: O(1) it  refreshes and displays fixed 6 modules
void monitorSystemLoad(SystemMonitor &monitor)
{
    refreshSystemHealth(monitor);

    cout << "\n================ 9.1 MONITOR SYSTEM LOAD ================\n";
    displayAllSubsystems(monitor);

    cout << "\nLoad Interpretation:\n";
    cout << "- Below 0.70  -> Normal\n";
    cout << "- 0.70 to 0.99 -> Warning\n";
    cout << "- 1.00 or more -> Overloaded\n";
}

//2. Track execution time
// Time Complexity: O(1) it reads and sums fixed 6 values
void trackExecutionTime(SystemMonitor &monitor)
{
    cout << "\n================ 9.2 TRACK EXECUTION TIME ================\n";

    cout << "Execution Times (simulated recent measurements):\n";
    cout << "Arrays       : " << monitor.arrays.lastExecTime << " ms\n";
    cout << "Linked Lists : " << monitor.linkedList.lastExecTime << " ms\n";
    cout << "Queues       : " << monitor.queues.lastExecTime << " ms\n";
    cout << "Trees        : " << monitor.trees.lastExecTime << " ms\n";
    cout << "Graphs       : " << monitor.graphs.lastExecTime << " ms\n";
    cout << "Hash Table   : " << monitor.hashing.lastExecTime << " ms\n";

    float total = monitor.arrays.lastExecTime +monitor.linkedList.lastExecTime +
        monitor.queues.lastExecTime +monitor.trees.lastExecTime +
        monitor.graphs.lastExecTime +monitor.hashing.lastExecTime;

    float avg = total / 6.0f;

    cout << "\nAverage execution time: " << fixed << setprecision(2) << avg << " ms\n";
}

//3. Detect bottlenecks
// Time Complexity: O(1) 
// ye 5 comparisons krta he to find slowest module among fixed 6, then updates flags and displays result
void clearBottleneckFlags(SystemMonitor &monitor)
{
    monitor.arrays.bottleneck = false;
    monitor.linkedList.bottleneck = false;
    monitor.queues.bottleneck = false;
    monitor.trees.bottleneck = false;
    monitor.graphs.bottleneck = false;
    monitor.hashing.bottleneck = false;
}

void detectBottlenecks(SystemMonitor &monitor)
{
    clearBottleneckFlags(monitor);

    SubsystemStatus* slowest = &monitor.arrays;

    if (monitor.linkedList.lastExecTime > slowest->lastExecTime) slowest = &monitor.linkedList;
    if (monitor.queues.lastExecTime > slowest->lastExecTime) slowest = &monitor.queues;
    if (monitor.trees.lastExecTime > slowest->lastExecTime) slowest = &monitor.trees;
    if (monitor.graphs.lastExecTime > slowest->lastExecTime) slowest = &monitor.graphs;
    if (monitor.hashing.lastExecTime > slowest->lastExecTime) slowest = &monitor.hashing;

    slowest->bottleneck = true;

    cout << "\n================ 9.3 DETECT BOTTLENECKS ================\n";
    cout << "Current bottleneck detected in module: " << slowest->name << endl;
    cout << "Reason: highest execution time = "
         << fixed << setprecision(2) << slowest->lastExecTime << " ms\n";

    if (slowest->overloaded)
        cout << "This module is also overloaded.\n";
}
//4 Optimize performance
// optimizeSubsystem: O(1) constant field updates per module and optimizePerformance: O(1) — applies to fixed 3 heavy modules
//ye optimize krta he 3 heavy modules ko by reducing active tasks, improving execution time and lowering error count, then refreshes health and displays updated status of all modules
void optimizeSubsystem(SubsystemStatus &s)
{
    if (s.activeTasks > 0)
        s.activeTasks = s.activeTasks - 2;

    if (s.activeTasks < 0)
        s.activeTasks = 0;

    if (s.lastExecTime > 0.5f)
        s.lastExecTime -= 0.5f;

    if (s.errorCount > 0)
        s.errorCount--;

    updateSubsystemHealth(s);
}

void optimizePerformance(SystemMonitor &monitor)
{
    cout << "\n================ 9.4 OPTIMIZE PERFORMANCE ================\n";
    cout << "Applying adaptive optimization...\n";
    cout << "- Reducing workload on heavy modules\n";
    cout << "- Improving execution times\n";
    cout << "- Lowering error pressure where possible\n\n";

    optimizeSubsystem(monitor.queues);
    optimizeSubsystem(monitor.graphs);
    optimizeSubsystem(monitor.trees);

    refreshSystemHealth(monitor);

    cout << "Optimization complete.\n";
    displayAllSubsystems(monitor);
}

//5. View system health
// Time Complexity: O(1) — iterates over fixed 6 modules
//ye krta he health view by counting how many modules are in each health category
void viewSystemHealth(SystemMonitor &monitor)
{
    refreshSystemHealth(monitor);
    cout << "\n================ 9.5 VIEW SYSTEM HEALTH ================\n";
    int healthyCount = 0;
    int warningCount = 0;
    int criticalCount = 0;

    SubsystemStatus systems[6] = {
            monitor.arrays,
            monitor.linkedList,
            monitor.queues,
            monitor.trees,
            monitor.graphs,
            monitor.hashing
    };

    for (int i = 0; i < 6; i++){
        if (systems[i].health == "HEALTHY") healthyCount++;
        else if (systems[i].health == "WARNING") warningCount++;
        else criticalCount++;
    }

    displayAllSubsystems(monitor);

    cout << "\nSystem Summary:\n";
    cout << "Healthy Modules : " << healthyCount << endl;
    cout << "Warning Modules : " << warningCount << endl;
    cout << "Critical Modules: " << criticalCount << endl;

    if (criticalCount > 0)
        cout << "Overall Health  : CRITICAL\n";
    else if (warningCount > 0)
        cout << "Overall Health  : WARNING\n";
    else
        cout << "Overall Health  : HEALTHY\n";
}
//ye function simulates a heavy load scenario 
//Time Complexity: O(1)
void simulateHeavyLoad(SystemMonitor &monitor)
{
    monitor.queues.activeTasks = 22;
    monitor.graphs.activeTasks = 21;
    monitor.graphs.lastExecTime = 6.20f;
    monitor.queues.lastExecTime = 4.80f;
    monitor.graphs.errorCount = 2;
    monitor.queues.errorCount = 2;
    refreshSystemHealth(monitor);

    cout << "\n[Monitoring] Heavy load simulated.\n";
}

// Main menu for system monitoring
void runMonitoringModule(int startChoice)
{
    SystemMonitor monitor;
    initMonitor(monitor);

    int choice;

    do
    {
        if (startChoice != 0) {
            choice = startChoice;
            startChoice = 0; 
        } else {
            cout << "\n============================================================\n";
            cout << "        SYSTEM MONITORING & ADAPTIVE OPTIMIZATION\n";
            cout << "============================================================\n";
            cout << "1. Monitor System Load\n";
            cout << "2. Track Execution Time\n";
            cout << "3. Detect Bottlenecks\n";
            cout << "4. Optimize Performance\n";
            cout << "5. View System Health\n";
            cout << "6. Simulate Heavy Load\n";
            cout << "0. Back\n";
            cout << "============================================================\n";
            cout << "Enter choice: ";
            cin >> choice;
        }

        switch (choice)
        {
            case 1:
                monitorSystemLoad(monitor);
                break;

            case 2:
                trackExecutionTime(monitor);
                break;

            case 3:
                detectBottlenecks(monitor);
                break;

            case 4:
                optimizePerformance(monitor);
                break;

            case 5:
                viewSystemHealth(monitor);
                break;

            case 6:
                simulateHeavyLoad(monitor);
                break;

            case 0:
                cout << "Returning...\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}