#include <iostream>
using namespace std;

// Core Modules — now accept a startChoice so the module
// can pre-select the right operation instead of showing menu
void runArrayModule(int startChoice = 0);
void runLinkedListModule(int startChoice = 0);
void runQueueModule(int startChoice = 0);
void runTreeModule(int startChoice = 0);
void runGraphModule(int startChoice = 0);
void runHashModule(int startChoice = 0);
void runMonitoringModule(int startChoice = 0);

// Scenario Functions
void runScenario1();
void runScenario2();
void runScenario3();
void runScenario4();
void runScenario5();
void runFullSimulation();


// HELPER FUNCTIONS
void clearInputBuffer()
{
    cin.clear();
    cin.ignore(1000, '\n');
}

void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    clearInputBuffer();
    cin.get();
}

void showTitle()
{
    cout << "\n============================================================\n";
    cout << "        IFAMDS - FOREST SIMULATION SYSTEM\n";
    cout << "============================================================\n";
}

// ============================================================
// 1. INPUT ENVIRONMENTAL DATA
// Maps each sub-option to the correct Array Module operation:
//   1 -> Add Sensor Reading       = Array option 2
//   2 -> Store in Dynamic Array   = Array option 2  (same action)
//   3 -> Compare with Baseline    = Array option 8
//   4 -> Validate / Filter Noise  = Array option 12
// ============================================================

void inputEnvironmentalDataMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "               1. INPUT ENVIRONMENTAL DATA\n";
        cout << "============================================================\n";
        cout << "1. Add Sensor Reading (Temperature, Smoke, Wind)\n";
        cout << "2. Store Data in Dynamic Array\n";
        cout << "3. Compare with Static Baseline\n";
        cout << "4. Validate and Filter Noise\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                // Add Sensor Reading -> Array Module option 2
                cout << "\nOpening Array Module: Add Sensor Reading...\n";
                runArrayModule(2);
                pauseScreen();
                break;

            case 2:
                // Store in Dynamic Array -> Array Module option 2
                cout << "\nOpening Array Module: Store Data in Dynamic Array...\n";
                runArrayModule(2);
                pauseScreen();
                break;

            case 3:
                // Compare with baseline -> Array Module option 8
                cout << "\nOpening Array Module: Compare with Baseline...\n";
                runArrayModule(8);
                pauseScreen();
                break;

            case 4:
                // Filter noise -> Array Module option 12
                cout << "\nOpening Array Module: Validate and Filter Noise...\n";
                runArrayModule(12);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}

// 2. VIEW FOREST GRID STATUS
// Maps each sub-option to the correct Array Module operation:
//   1 -> Display 1D Time Series   = Array option 5
//   2 -> Display 2D Forest Matrix = Array option 6
//   3 -> View Zone-wise Conditions= Array option 9

void forestGridStatusMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "               2. VIEW FOREST GRID STATUS\n";
        cout << "============================================================\n";
        cout << "1. Display 1D Time Series Data\n";
        cout << "2. Display 2D Forest Zone Matrix\n";
        cout << "3. View Zone-wise Conditions\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                // 1D time series -> sensor readings display = Array option 5
                cout << "\nOpening Array Module: Display 1D Time Series...\n";
                runArrayModule(5);
                pauseScreen();
                break;

            case 2:
                // 2D grid -> static grid display = Array option 6
                cout << "\nOpening Array Module: Display 2D Forest Zone Matrix...\n";
                runArrayModule(6);
                pauseScreen();
                break;

            case 3:
                // Zone-wise conditions -> anomaly detection = Array option 9
                cout << "\nOpening Array Module: View Zone-wise Conditions...\n";
                runArrayModule(9);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}

// 3. EVENT MEMORY SYSTEM
// Maps each sub-option to the correct LinkedList Module operation:
//   1 -> Store Event              = LL option 2
//   2 -> Traverse Forward         = LL option 4
//   3 -> Traverse Backward        = LL option 10
//   4 -> Circular Event Monitoring= LL option 17
//   5 -> Restore Last Stable State= LL option 14


void eventMemoryMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "                 3. EVENT MEMORY SYSTEM\n";
        cout << "============================================================\n";
        cout << "1. Store Event (Linked List)\n";
        cout << "2. Traverse Event History Forward\n";
        cout << "3. Traverse Event History Backward\n";
        cout << "4. Circular Event Monitoring\n";
        cout << "5. Restore Last Stable State\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                // Store event -> Add Raw Event to L1 = LL option 2
                cout << "\nOpening Linked List Module: Store Event...\n";
                runLinkedListModule(2);
                pauseScreen();
                break;

            case 2:
                // Traverse forward -> Traverse L1 forward = LL option 4
                cout << "\nOpening Linked List Module: Traverse Forward...\n";
                runLinkedListModule(4);
                pauseScreen();
                break;

            case 3:
                // Traverse backward -> Traverse L5 backward = LL option 10
                cout << "\nOpening Linked List Module: Traverse Backward...\n";
                runLinkedListModule(10);
                pauseScreen();
                break;

            case 4:
                // Circular monitoring -> Run Circular Monitor = LL option 17
                cout << "\nOpening Linked List Module: Circular Event Monitoring...\n";
                runLinkedListModule(17);
                pauseScreen();
                break;

            case 5:
                // Restore stable state = LL option 14
                cout << "\nOpening Linked List Module: Restore Last Stable State...\n";
                runLinkedListModule(14);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}


// 4. FIRE DETECTION AND CONTROL
// Maps each sub-option to the correct module:
//   1 -> Detect Fire Risk          = Array option 9
//   2 -> Trigger Emergency Alert   = Queue option 6  (add emergency task)
//   3 -> Priority-Based Response   = Queue option 9  (process priority queue)
//   4 -> Simulate Fire Spread BFS  = Graph option 3
//   5 -> Allocate Resources        = Tree option 5

void fireDetectionMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "              4. FIRE DETECTION AND CONTROL\n";
        cout << "============================================================\n";
        cout << "1. Detect Fire Risk (Threshold Check)\n";
        cout << "2. Trigger Emergency Alert\n";
        cout << "3. Priority-Based Fire Response\n";
        cout << "4. Simulate Fire Spread (Graph BFS)\n";
        cout << "5. Allocate Firefighting Resources\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                // Threshold check -> Array anomaly detection = option 9
                cout << "\nOpening Array Module: Detect Fire Risk...\n";
                runArrayModule(9);
                pauseScreen();
                break;

            case 2:
                // Emergency alert -> Queue emergency enqueue = option 6
                cout << "\nOpening Queue Module: Trigger Emergency Alert...\n";
                runQueueModule(6);
                pauseScreen();
                break;

            case 3:
                // Priority response -> Queue process priority = option 9
                cout << "\nOpening Queue Module: Priority-Based Fire Response...\n";
                runQueueModule(9);
                pauseScreen();
                break;

            case 4:
                // BFS fire spread -> Graph BFS = option 3
                cout << "\nOpening Graph Module: Simulate Fire Spread (BFS)...\n";
                runGraphModule(3);
                pauseScreen();
                break;

            case 5:
                // Resource allocation -> Tree equipment = option 5
                cout << "\nOpening Tree Module: Allocate Firefighting Resources...\n";
                runTreeModule(5);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}

// 5. TASK SCHEDULING SYSTEM
// Maps each sub-option to the correct Queue Module operation:
//   1 -> Add Routine Task          = Queue option 1
//   2 -> Add Surveillance Task     = Queue option 3
//   3 -> Add Emergency Task        = Queue option 6
//   4 -> Process Tasks FIFO/Prio   = Queue option 2
//   5 -> Pause and Resume Tasks    = Queue option 10


void taskSchedulingMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "               5. TASK SCHEDULING SYSTEM\n";
        cout << "============================================================\n";
        cout << "1. Add Routine Task (Queue)\n";
        cout << "2. Add Surveillance Task\n";
        cout << "3. Add Emergency Task (Priority Queue)\n";
        cout << "4. Process Tasks (FIFO / Priority)\n";
        cout << "5. Pause and Resume Tasks\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                // Add routine task = Queue option 1
                cout << "\nOpening Queue Module: Add Routine Task...\n";
                runQueueModule(1);
                pauseScreen();
                break;

            case 2:
                // Add surveillance task = Queue option 3
                cout << "\nOpening Queue Module: Add Surveillance Task...\n";
                runQueueModule(3);
                pauseScreen();
                break;

            case 3:
                // Add emergency task = Queue option 6
                cout << "\nOpening Queue Module: Add Emergency Task...\n";
                runQueueModule(6);
                pauseScreen();
                break;

            case 4:
                // Process tasks = Queue option 2 (dequeue/process FIFO)
                cout << "\nOpening Queue Module: Process Tasks...\n";
                runQueueModule(2);
                pauseScreen();
                break;

            case 5:
                // Pause/Resume = Queue option 10 (or whichever pause option exists)
                cout << "\nOpening Queue Module: Pause and Resume Tasks...\n";
                runQueueModule(10);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}


// 6. DECISION SYSTEM
// Maps each sub-option to the correct Tree Module operation:
//   1 -> Compute Risk Score        = Tree option 1
//   2 -> Zone-Level Decision Tree  = Tree option 2
//   3 -> Regional Decision         = Tree option 3
//   4 -> Global Emergency Decision = Tree option 4
//   5 -> Execute Final Action      = Tree option 5

void decisionSystemMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "                  6. DECISION SYSTEM\n";
        cout << "============================================================\n";
        cout << "1. Compute Risk Score\n";
        cout << "2. Zone-Level Decision Tree\n";
        cout << "3. Regional Decision Processing\n";
        cout << "4. Global Emergency Decision\n";
        cout << "5. Execute Final Action\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                cout << "\nOpening Tree Module: Compute Risk Score...\n";
                runTreeModule(1);
                pauseScreen();
                break;

            case 2:
                cout << "\nOpening Tree Module: Zone-Level Decision Tree...\n";
                runTreeModule(2);
                pauseScreen();
                break;

            case 3:
                cout << "\nOpening Tree Module: Regional Decision Processing...\n";
                runTreeModule(3);
                pauseScreen();
                break;

            case 4:
                cout << "\nOpening Tree Module: Global Emergency Decision...\n";
                runTreeModule(4);
                pauseScreen();
                break;

            case 5:
                cout << "\nOpening Tree Module: Execute Final Action...\n";
                runTreeModule(5);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}


// 7. SPATIAL ROUTING SYSTEM
// Maps each sub-option to the correct Graph Module operation:
//   1 -> Load Graph Adjacency List    = Graph option 1
//   2 -> Load Graph Adjacency Matrix  = Graph option 2
//   3 -> BFS Traversal                = Graph option 3
//   4 -> DFS Traversal                = Graph option 4
//   5 -> Compute Safe Path            = Graph option 5
//   6 -> Update Blocked Routes        = Graph option 6


void spatialRoutingMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "               7. SPATIAL ROUTING SYSTEM\n";
        cout << "============================================================\n";
        cout << "1. Load Graph (Adjacency List)\n";
        cout << "2. Load Graph (Adjacency Matrix)\n";
        cout << "3. BFS Traversal (Fire Spread)\n";
        cout << "4. DFS Traversal (Deep Analysis)\n";
        cout << "5. Compute Safe Path\n";
        cout << "6. Update Blocked Routes\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                cout << "\nOpening Graph Module: Load Adjacency List...\n";
                runGraphModule(1);
                pauseScreen();
                break;

            case 2:
                cout << "\nOpening Graph Module: Load Adjacency Matrix...\n";
                runGraphModule(2);
                pauseScreen();
                break;

            case 3:
                cout << "\nOpening Graph Module: BFS Fire Spread Traversal...\n";
                runGraphModule(3);
                pauseScreen();
                break;

            case 4:
                cout << "\nOpening Graph Module: DFS Deep Analysis...\n";
                runGraphModule(4);
                pauseScreen();
                break;

            case 5:
                cout << "\nOpening Graph Module: Compute Safe Path...\n";
                runGraphModule(5);
                pauseScreen();
                break;

            case 6:
                cout << "\nOpening Graph Module: Update Blocked Routes...\n";
                runGraphModule(6);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}


// 8. HASH-BASED FAST ACCESS SYSTEM
// Maps each sub-option to the correct Hash Module operation:
//   1 -> Insert Data               = Hash option 1
//   2 -> Retrieve Data             = Hash option 2
//   3 -> Handle Collisions         = Hash option 3
//   4 -> Update Cache              = Hash option 4
//   5 -> View Index Table          = Hash option 5


void hashAccessMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "           8. HASH-BASED FAST ACCESS SYSTEM\n";
        cout << "============================================================\n";
        cout << "1. Insert Data (Hash Table)\n";
        cout << "2. Retrieve Data (O(1) Access)\n";
        cout << "3. Handle Collisions\n";
        cout << "4. Update Cache\n";
        cout << "5. View Index Table\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                cout << "\nOpening Hash Module: Insert Data...\n";
                runHashModule(1);
                pauseScreen();
                break;

            case 2:
                cout << "\nOpening Hash Module: Retrieve Data...\n";
                runHashModule(2);
                pauseScreen();
                break;

            case 3:
                cout << "\nOpening Hash Module: Handle Collisions...\n";
                runHashModule(3);
                pauseScreen();
                break;

            case 4:
                cout << "\nOpening Hash Module: Update Cache...\n";
                runHashModule(4);
                pauseScreen();
                break;

            case 5:
                cout << "\nOpening Hash Module: View Index Table...\n";
                runHashModule(5);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}


// 9. SYSTEM MONITORING
// Maps each sub-option to the correct Monitoring Module operation:
//   1 -> Monitor System Load       = Monitoring option 1
//   2 -> Track Execution Time      = Monitoring option 2
//   3 -> Detect Bottlenecks        = Monitoring option 3
//   4 -> Optimize Performance      = Monitoring option 4
//   5 -> View System Health        = Monitoring option 5

void systemMonitoringMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "                 9. SYSTEM MONITORING\n";
        cout << "============================================================\n";
        cout << "1. Monitor System Load\n";
        cout << "2. Track Execution Time\n";
        cout << "3. Detect Bottlenecks\n";
        cout << "4. Optimize Performance\n";
        cout << "5. View System Health\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                cout << "\nOpening Monitoring Module: Monitor System Load...\n";
                runMonitoringModule(1);
                pauseScreen();
                break;

            case 2:
                cout << "\nOpening Monitoring Module: Track Execution Time...\n";
                runMonitoringModule(2);
                pauseScreen();
                break;

            case 3:
                cout << "\nOpening Monitoring Module: Detect Bottlenecks...\n";
                runMonitoringModule(3);
                pauseScreen();
                break;

            case 4:
                cout << "\nOpening Monitoring Module: Optimize Performance...\n";
                runMonitoringModule(4);
                pauseScreen();
                break;

            case 5:
                cout << "\nOpening Monitoring Module: View System Health...\n";
                runMonitoringModule(5);
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}


// 10. SCENARIO SIMULATION


void scenarioSimulationMenu()
{
    int choice;

    do
    {
        cout << "\n============================================================\n";
        cout << "               10. SCENARIO SIMULATION\n";
        cout << "============================================================\n";
        cout << "1. Cascading Fire Scenario\n";
        cout << "2. Sensor Failure Scenario\n";
        cout << "3. Multi-Factor Anomaly Scenario\n";
        cout << "4. System Overload Scenario\n";
        cout << "5. Global Emergency Scenario\n";
        cout << "6. Run Full System Simulation\n";
        cout << "0. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                runScenario1();
                pauseScreen();
                break;

            case 2:
                runScenario2();
                pauseScreen();
                break;

            case 3:
                runScenario3();
                pauseScreen();
                break;

            case 4:
                runScenario4();
                pauseScreen();
                break;

            case 5:
                runScenario5();
                pauseScreen();
                break;

            case 6:
                runFullSimulation();
                pauseScreen();
                break;

            case 0:
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
                pauseScreen();
        }

    } while (choice != 0);
}


// MAIN FUNCTION
int main()
{
    int choice;

    do
    {
        showTitle();

        cout << "\n===================== MAIN MENU =====================\n";
        cout << "1.  Input Environmental Data\n";
        cout << "2.  View Forest Grid Status\n";
        cout << "3.  Event Memory System\n";
        cout << "4.  Fire Detection and Control\n";
        cout << "5.  Task Scheduling System\n";
        cout << "6.  Decision System\n";
        cout << "7.  Spatial Routing System\n";
        cout << "8.  Hash-Based Fast Access System\n";
        cout << "9.  System Monitoring\n";
        cout << "10. Scenario Simulation\n";
        cout << "0.  Exit\n";
        cout << "=====================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "\nInvalid input. Please enter a number.\n";
            clearInputBuffer();
            pauseScreen();
            continue;
        }

        switch (choice)
        {
            case 1:
                inputEnvironmentalDataMenu();
                break;

            case 2:
                forestGridStatusMenu();
                break;

            case 3:
                eventMemoryMenu();
                break;

            case 4:
                fireDetectionMenu();
                break;

            case 5:
                taskSchedulingMenu();
                break;

            case 6:
                decisionSystemMenu();
                break;

            case 7:
                spatialRoutingMenu();
                break;

            case 8:
                hashAccessMenu();
                break;

            case 9:
                systemMonitoringMenu();
                break;

            case 10:
                scenarioSimulationMenu();
                break;

            case 0:
                cout << "\nSystem closed successfully.\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
                pauseScreen();
        }

    } while (choice != 0);

    return 0;
}