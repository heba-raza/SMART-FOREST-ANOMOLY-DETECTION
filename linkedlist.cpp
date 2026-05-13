#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
using namespace std;


const float NOISE_DELTA_LL   = 10.0;  //max normal change
const float ANOMALY_THETA_LL = 15.0;  //deviation from normal
const float STABILITY_EPS    = 2.0;   //stable if change < this
const float MAX_VALID_TEMP   = 100.0; //physically impossible above
const float MIN_VALID_TEMP   = 0.0;   //physically impossible below
const float NORMAL_TEMP      = 25.0;  //baseline temperature


struct ForestEvent {
    float temperature;   
    float smoke;         
    float humidity;      
    int   zoneID;        
    int   timeStamp;//time order (1,2,3,...)
    bool  isValid;      
    bool  isAnomaly;     
    string status;// raw, verified, anomaly
};

// Singly Linked List Node structure
struct SinglyNode {
    ForestEvent data;    
    SinglyNode* next;   
};
//L1 (Raw), L2 (Verified), L3 (Anomaly)
struct SinglyList {
    SinglyNode* head;    
    SinglyNode* tail; // for O(1) insert at end
    int         count;   
    string      name;    
};

// Time Complexity: O(1)
void initSingly(SinglyList &list, string listName) {
    list.head  = nullptr;
    list.tail  = nullptr;
    list.count = 0;
    list.name  = listName;
    cout << "[" << listName << "] Initialized (empty singly linked list)." << endl;
}

//singly linked list insert at end (used for L1 raw events)
// Time Complexity: O(1) using tail pointer
void insertSingly(SinglyList &list, ForestEvent event) {
    SinglyNode* newNode = new SinglyNode();
    newNode->data = event;
    newNode->next = nullptr;

    if (list.head == nullptr) {
        // List is empty  new node is both head and tail
        list.head = newNode;
        list.tail = newNode;
    } else {
        // Attach after last node
        list.tail->next = newNode;
        list.tail       = newNode;
    }
    list.count++;
    cout << "[" << list.name << "] Event added -> "
         << "Zone:" << event.zoneID
         << " Time:" << event.timeStamp
         << " Temp:" << event.temperature << "C"
         << " Smoke:" << event.smoke
         << " Status:" << event.status << endl;
}

//singly linked list traversal (used for displaying L1, L2, L3)
// Time Complexity: O(n)
void traverseSingly(const SinglyList &list) {
    if (list.head == nullptr) {
        cout << "[" << list.name << "] List is empty." << endl;
        return;
    }

    cout << "\n--- " << list.name << " Forward Traversal ---" << endl;
    cout << left
         << setw(6)  << "Time"
         << setw(8)  << "Zone"
         << setw(10) << "Temp(C)"
         << setw(10) << "Smoke"
         << setw(12) << "Humidity"
         << setw(12) << "Status" << endl;
    cout << string(58, '-') << endl;

    SinglyNode* curr = list.head;
    while (curr != nullptr) {
        cout << left
                << setw(6)  << curr->data.timeStamp
                << setw(8)  << curr->data.zoneID
                << setw(10) << curr->data.temperature
                << setw(10) << curr->data.smoke
                << setw(12) << curr->data.humidity
                << setw(12) << curr->data.status << endl;
        curr = curr->next;
    }
    cout << "Total events: " << list.count << endl;
}
//singly linked list delete
// Time Complexity: O(n)
void clearSingly(SinglyList &list) {
    SinglyNode* curr = list.head;
    while (curr != nullptr) {
        SinglyNode* temp = curr;
        curr = curr->next;
        delete temp;
    }
    list.head  = nullptr;
    list.tail  = nullptr;
    list.count = 0;
    cout << "[" << list.name << "] Cleared." << endl;
}

//L2  and L3 are built from L1 after verification and filtering
// Time Complexity: O(n)
void verifyAndFilter(SinglyList &L1, SinglyList &L2, SinglyList &L3) {
    cout << "\n--- Verifying L1 events -> L2 (verified) & L3 (anomaly) ---" << endl;

    if (L1.head == nullptr) {
        cout << "L1 is empty. Nothing to verify." << endl;
        return;
    }

    SinglyNode* curr = L1.head;
    SinglyNode* prev = nullptr;
    int verified = 0, noisy = 0, anomalies = 0;

    while (curr != nullptr) {
        ForestEvent &e = curr->data;
        bool invalid = false;
        bool noise   = false;
       // bool anomaly = false;

//physical validity check
        if (e.temperature < MIN_VALID_TEMP || e.temperature > MAX_VALID_TEMP) {
            invalid = true;
            cout << "  [INVALID] Time:" << e.timeStamp
                 << " Temp=" << e.temperature << " out of physical range." << endl;
        }

//noise check
        if (!invalid && prev != nullptr) {
            float diff = fabs(e.temperature - prev->data.temperature);
            if (diff >= NOISE_DELTA_LL) {
                noise = true;
                cout << "  [NOISE]   Time:" << e.timeStamp
                     << " Spike detected diff=" << diff << "C" << endl;
                noisy++;
            }
        }

//anomaly check (deviation from normal)
        if (!invalid && !noise) {
            float dev = fabs(e.temperature - NORMAL_TEMP);
            if (dev > ANOMALY_THETA_LL) {
               // anomaly = true;
                ForestEvent ae = e;
                ae.status    = "ANOMALY";
                ae.isAnomaly = true;
                insertSingly(L3, ae);
                anomalies++;
                cout << "  [ANOMALY] Time:" << e.timeStamp
                     << " Dev from normal=" << dev << "C -> sent to L3" << endl;
            } else {
                // Valid and normal — goes to L2
                ForestEvent ve = e;
                ve.status  = "VERIFIED";
                ve.isValid = true;
                insertSingly(L2, ve);
                verified++;
            }
        }

        prev = (!invalid && !noise) ? curr : prev;
        curr = curr->next;
    }

    cout << "\n  Results -> Verified:" << verified
         << "  Noisy(dropped):" << noisy
         << "  Anomalies:" << anomalies << endl;
}


//doubly linked list 
struct DoublyNode {
    ForestEvent  data;   
    DoublyNode*  next;  
    DoublyNode*  prev;   
};

struct DoublyList {
    DoublyNode* head;    
    DoublyNode* tail;    
    int         count;   
    string      name;    
};
// Time Complexity: O(1)
void initDoubly(DoublyList &list, string listName) {
    list.head  = nullptr;
    list.tail  = nullptr;
    list.count = 0;
    list.name  = listName;
    cout << "[" << listName << "] Initialized (empty doubly linked list)." << endl;
}

//doubly linked list insert at end (used for L4 forward correction chain)
// Time Complexity: O(1) using tail pointer
void insertDoubly(DoublyList &list, ForestEvent event) {
    DoublyNode* newNode = new DoublyNode();
    newNode->data = event;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (list.head == nullptr) {
        list.head = newNode;
        list.tail = newNode;
    } else {
        newNode->prev   = list.tail;  
        list.tail->next = newNode;    
        list.tail       = newNode;    
    }
    list.count++;
    cout << "[" << list.name << "] Event inserted -> "
         << "Zone:" << event.zoneID
         << " Time:" << event.timeStamp
         << " Temp:" << event.temperature << "C"
         << " Status:" << event.status << endl;
}

//double linked list forward traversal  and backward traversal 
// Time Complexity: O(n)
void traverseDoublyForward(const DoublyList &list) {
    if (list.head == nullptr) {
        cout << "[" << list.name << "] List is empty." << endl;
        return;
    }
    cout << "\n--- " << list.name << " FORWARD Traversal (head → tail) ---" << endl;
    cout << left
         << setw(6)  << "Time"
         << setw(8)  << "Zone"
         << setw(10) << "Temp(C)"
         << setw(10) << "Smoke"
         << setw(12) << "Status" << endl;
    cout << string(46, '-') << endl;

    DoublyNode* curr = list.head;
    while (curr != nullptr) {
        cout << left
             << setw(6)  << curr->data.timeStamp
             << setw(8)  << curr->data.zoneID
             << setw(10) << curr->data.temperature
             << setw(10) << curr->data.smoke
             << setw(12) << curr->data.status << endl;
        curr = curr->next;
    }
}

//doubly linked list backward traversal (used for L5 backward correction chain)
// Time Complexity: O(n)
void traverseDoublyBackward(const DoublyList &list) {
    if (list.tail == nullptr) {
        cout << "[" << list.name << "] List is empty." << endl;
        return;
    }

    cout << "\n--- " << list.name << " BACKWARD Traversal (tail → head) ---" << endl;
    cout << left
         << setw(6)  << "Time"
         << setw(8)  << "Zone"
         << setw(10) << "Temp(C)"
         << setw(10) << "Smoke"
         << setw(12) << "Status" << endl;
    cout << string(46, '-') << endl;

    DoublyNode* curr = list.tail;
    while (curr != nullptr) {
        cout << left
             << setw(6)  << curr->data.timeStamp
             << setw(8)  << curr->data.zoneID
             << setw(10) << curr->data.temperature
             << setw(10) << curr->data.smoke
             << setw(12) << curr->data.status << endl;
        curr = curr->prev;
    }
}
//L4 forward correction
//this is used when we get a new correct value, fix all future events too.
// Time Complexity: O(n)
void forwardCorrection(DoublyList &L4, int targetTime, float newTemp) {
    cout << "\n--- L4: Forward Correction from Time:" << targetTime
         << " -> New Temp:" << newTemp << "C ---" << endl;

    DoublyNode* curr = L4.head;

    //Find the target node
    while (curr != nullptr && curr->data.timeStamp != targetTime)
        curr = curr->next;

    if (curr == nullptr) {
        cout << "  Event at Time:" << targetTime << " not found." << endl;
        return;
    }

    //Correct this node
    float oldTemp = curr->data.temperature;
    curr->data.temperature = newTemp;
    curr->data.status      = "CORRECTED";
    cout << "  Corrected Time:" << targetTime
         << " Temp: " << oldTemp << " -> " << newTemp << "C" << endl;

    //Propagate correction forward
    float adjustment = newTemp - oldTemp;
    curr = curr->next;
    while (curr != nullptr) {
        curr->data.temperature += adjustment;
        curr->data.status       = "FWD-UPDATED";
        cout << "  Forward update Time:" << curr->data.timeStamp
             << " Temp now: " << curr->data.temperature << "C" << endl;
        curr = curr->next;
    }
    cout << "  [Forward correction complete]" << endl;
}
//L5 backward correction
//this is used when we get a new correct value fix all past events too.
// Time Complexity: O(n)
void backwardCorrection(DoublyList &L5, int targetTime, float newTemp) {
    cout << "\n--- L5: Backward Correction from Time:" << targetTime
         << " -> New Temp:" << newTemp << "C ---" << endl;

    DoublyNode* curr = L5.tail;

    //Find target from tail going backward
    while (curr != nullptr && curr->data.timeStamp != targetTime)
        curr = curr->prev;

    if (curr == nullptr) {
        cout << "  Event at Time:" << targetTime << " not found." << endl;
        return;
    }

    // Correct this node
    float oldTemp = curr->data.temperature;
    curr->data.temperature = newTemp;
    curr->data.status      = "CORRECTED";
    cout << "  Corrected Time:" << targetTime
         << " Temp: " << oldTemp << " -> " << newTemp << "C" << endl;

    //Propagate correction backward
    float adjustment = newTemp - oldTemp;
    curr = curr->prev;
    while (curr != nullptr) {
        curr->data.temperature += adjustment;
        curr->data.status       = "BWD-UPDATED";
        cout << "  Backward update Time:" << curr->data.timeStamp
             << " Temp now: " << curr->data.temperature << "C" << endl;
        curr = curr->prev;
    }
    cout << "  [Backward correction complete]" << endl;
}


// Time Complexity: O(n)
void syncAllStates(DoublyList &L6, float globalTemp) {
    cout << "\n--- L6: Synchronizing all states to Temp:" << globalTemp << "C ---" << endl;

    DoublyNode* curr = L6.head;
    int updated = 0;
    while (curr != nullptr) {
        curr->data.temperature = globalTemp;
        curr->data.status      = "SYNCED";
        curr = curr->next;
        updated++;
    }
    cout << "  " << updated << " nodes synchronized." << endl;
}

// L7: Restore last stable state (used after a major anomaly to revert to last known good state)
// Time Complexity: O(n)
DoublyNode* restoreLastStable(const DoublyList &list) {
    cout << "\n--- Restoring Last Stable State in " << list.name << " ---" << endl;

    DoublyNode* curr = list.tail;
    while (curr != nullptr) {
        if (curr->data.status == "VERIFIED" ||
            curr->data.status == "SYNCED"   ||
            curr->data.isValid) {
            cout << "  [FOUND] Last stable event at Time:"
                 << curr->data.timeStamp
                 << " Zone:" << curr->data.zoneID
                 << " Temp:" << curr->data.temperature << "C"
                 << " Status:" << curr->data.status << endl;
            return curr;
        }
        curr = curr->prev;
    }

    cout << "  No stable state found in " << list.name << endl;
    return nullptr;
}
void clearDoubly(DoublyList &list) {
    DoublyNode* curr = list.head;
    while (curr != nullptr) {
        DoublyNode* temp = curr;
        curr = curr->next;
        delete temp;
    }
    list.head  = nullptr;
    list.tail  = nullptr;
    list.count = 0;
}


//L8:Calculate moving average over a window
// Time Complexity: O(n * windowSize)   
// Node for Circular Linked List
struct CircularNode {
    ForestEvent    data;   
    CircularNode*  next;   
};

struct CircularList {
    CircularNode* head;    
    CircularNode* tail;   
    int   count;  
    string name;    
};

// Time Complexity: O(1)
void initCircular(CircularList &list, string listName) {
    list.head  = nullptr;
    list.tail  = nullptr;
    list.count = 0;
    list.name  = listName;
    cout << "[" << listName << "] Initialized (empty circular linked list)." << endl;
}

// Time Complexity: O(1)
void insertCircular(CircularList &list, ForestEvent event) {
    CircularNode* newNode = new CircularNode();
    newNode->data = event;

    if (list.head == nullptr) {
        // First node  points to itself
        newNode->next = newNode;
        list.head     = newNode;
        list.tail     = newNode;
    } else {
    
        newNode->next   = list.head;   
        list.tail->next = newNode;    
        list.tail       = newNode;    
    }
    list.count++;
    cout << "[" << list.name << "] Zone:" << event.zoneID
         << " Temp:" << event.temperature << "C added to loop." << endl;
}

// Circular linked list traversal (used for L9 emergency monitoring and L10 stability monitoring)
// Time Complexity: O(n * cycles)
void traverseCircular(const CircularList &list, int cycles) {
    if (list.head == nullptr) {
        cout << "[" << list.name << "] List is empty." << endl;
        return;
    }

    cout << "\n--- " << list.name << " Circular Monitoring ("
         << cycles << " cycle(s)) ---" << endl;

    CircularNode* curr = list.head;
    int totalVisits    = list.count * cycles;

    cout << left
         << setw(8)  << "Cycle"
         << setw(6)  << "Step"
         << setw(8)  << "Zone"
         << setw(10) << "Temp(C)"
         << setw(10) << "Smoke"
         << setw(12) << "Status" << endl;
    cout << string(54, '-') << endl;

    int visited = 0;
    int cycle   = 1;
    int step    = 1;

    while (visited < totalVisits) {
        cout << left
             << setw(8)  << cycle
             << setw(6)  << step
             << setw(8)  << curr->data.zoneID
             << setw(10) << curr->data.temperature
             << setw(10) << curr->data.smoke
             << setw(12) << curr->data.status << endl;

        curr = curr->next;
        visited++;
        step++;
        if (visited % list.count == 0) {
            cout << "  -- End of cycle " << cycle << " --" << endl;
            cycle++;
            step = 1;
        }
    }
}

//L9: Emergency Monitoring Loop 
//Only activates when danger is detected
//Time Complexity: O(n)
void emergencyMonitor(const CircularList &L9) {
    if (L9.head == nullptr) {
        cout << "[L9] Emergency loop is empty." << endl;
        return;
    }

    cout << "\n--- L9: EMERGENCY Monitoring Loop ---" << endl;
    cout << "Scanning all zones for danger..." << endl;

    CircularNode* curr      = L9.head;
    int           emergency = 0;

    // Visit every node once
    do {
        float t = curr->data.temperature;
        float s = curr->data.smoke;
        float h = curr->data.humidity;

        string alert = "";
        if (t > 45.0)  alert += "FIRE_RISK ";
        if (s > 70.0)  alert += "SMOKE_ALERT ";
        if (h < 20.0)  alert += "DRY_ZONE ";

        if (!alert.empty()) {
            cout << "  [!!!] Zone:" << curr->data.zoneID
                 << " Temp:" << t << " Smoke:" << s
                 << " Humid:" << h << " -> " << alert << endl;
            emergency++;
        } else {
            cout << "  [ OK] Zone:" << curr->data.zoneID
                 << " Temp:" << t << " -> Safe" << endl;
        }

        curr = curr->next;
    } while (curr != L9.head);  // stop when one full loop is completed

    if (emergency == 0)
        cout << "  All zones safe. No emergency detected." << endl;
    else
        cout << "  EMERGENCY: " << emergency << " zone(s) in danger!" << endl;
}

//L10:stability Monitoring Loop
// Monitors if conditions are stable (small changes)
// Time Complexity: O(n)
void stabilityMonitor(const CircularList &L10) {
    if (L10.head == nullptr || L10.count < 2) {
        cout << "[L10] Not enough data for stability check." << endl;
        return;
    }

    cout << "\n--- L10: Stability Monitoring Loop ---" << endl;

    CircularNode* curr    = L10.head->next;  // start from second node
    CircularNode* prevNode = L10.head;
    int stable   = 0;
    int unstable = 0;

    // Visit all nodes once (stop when back to head)
    do {
        float diff = fabs(curr->data.temperature - prevNode->data.temperature);

        if (diff < STABILITY_EPS) {
            cout << "  [STABLE]   Zone:" << curr->data.zoneID
                 << " Change=" << diff << "C (< " << STABILITY_EPS << ")" << endl;
            stable++;
        } else {
            cout << "  [UNSTABLE] Zone:" << curr->data.zoneID
                 << " Change=" << diff << "C (>= " << STABILITY_EPS << ")" << endl;
            unstable++;
        }

        prevNode = curr;
        curr     = curr->next;
    } while (curr != L10.head);

    cout << "\n  Stable zones:" << stable
         << "  Unstable zones:" << unstable << endl;
    if (unstable == 0)
        cout << "  RESULT: Forest environment is STABLE." << endl;
    else
        cout << "  RESULT: Environment has UNSTABLE zones. Monitor closely." << endl;
}
void clearCircular(CircularList &list) {
    if (list.head == nullptr) return;

    // Break the circle first (only if tail is valid)
    if (list.tail != nullptr && list.tail->next != nullptr)
        list.tail->next = nullptr;

    CircularNode* curr = list.head;
    while (curr != nullptr) {
        CircularNode* temp = curr;
        curr = curr->next;
        delete temp;
    }
    list.head  = nullptr;
    list.tail  = nullptr;
    list.count = 0;
}


// Helper function to create a ForestEvent with given parameters
ForestEvent makeEvent(int zone, int time, float temp,float smoke, float humidity, string status) {
        ForestEvent e;
        e.zoneID      = zone;
        e.timeStamp   = time;
        e.temperature = temp;
        e.smoke       = smoke;
        e.humidity    = humidity;
        e.status      = status;
        e.isValid     = (status == "VERIFIED" || status == "RAW");
        e.isAnomaly   = (status == "ANOMALY");
    return e;
}

void showLinkedListMenu() {
    cout << "\n========================================" << endl;
    cout << "   LINKED LIST MODULE MENU" << endl;
    cout << "========================================" << endl;
    cout << " -- SINGLY LINKED (L1/L2/L3) --" << endl;
    cout << " 1. Initialize Singly Lists (L1,L2,L3)" << endl;
    cout << " 2. Add Raw Event to L1" << endl;
    cout << " 3. Verify L1 -> Filter to L2 & L3" << endl;
    cout << " 4. Traverse L1 (Raw Events)" << endl;
    cout << " 5. Traverse L2 (Verified Events)" << endl;
    cout << " 6. Traverse L3 (Anomaly Events)" << endl;
    cout << "--- DOUBLY LINKED (L4/L5/L6) ---" << endl;
    cout << " 7. Initialize Doubly Lists (L4,L5,L6)" << endl;
    cout << " 8. Add Event to L4/L5/L6" << endl;
    cout << " 9. Traverse Forward (L4)" << endl;
    cout << "10. Traverse Backward (L5)" << endl;
    cout << "11. Forward Correction (L4)" << endl;
    cout << "12. Backward Correction (L5)" << endl;
    cout << "13. Sync All States (L6)" << endl;
    cout << "14. Restore Last Stable State" << endl;
    cout << "--- CIRCULAR (L7/L8/L9/L10) ---" << endl;
    cout << "15. Initialize Circular Lists" << endl;
    cout << "16. Add Zone to Monitoring Loop" << endl;
    cout << "17. Run Circular Monitor (L7 - local)" << endl;
    cout << "18. Run System-Wide Monitor (L8)" << endl;
    cout << "19. Run Emergency Monitor (L9)" << endl;
    cout << "20. Run Stability Monitor (L10)" << endl;
    cout << " 0. Back to Main Menu" << endl;
    cout << "========================================" << endl;
    cout << "Enter choice: ";
}


//startChoice: agar 0 se alag ho, toh seedha woh option chalega
void runLinkedListModule(int startChoice) {

    // Create all list instances
    SinglyList   L1, L2, L3;
    DoublyList   L4, L5, L6;
    CircularList L7, L8, L9, L10;

    bool singlyReady   = true;
    bool doublyReady   = true;
    bool circularReady = true;

    initSingly(L1, "L1-Raw");
    initSingly(L2, "L2-Verified");
    initSingly(L3, "L3-Anomaly");
    initDoubly(L4, "L4-ForwardChain");
    initDoubly(L5, "L5-BackwardChain");
    initDoubly(L6, "L6-SyncChain");
    initCircular(L7,  "L7-LocalLoop");
    initCircular(L8,  "L8-SystemLoop");
    initCircular(L9,  "L9-EmergencyLoop");
    initCircular(L10, "L10-StabilityLoop");
    cout << "\n[ALL LISTS INITIALIZED AUTOMATICALLY]\n" << endl;

    int choice;
    int globalTime = 1;  // auto increment timestamp

    do {
        // Agar startChoice diya gaya hai toh seedha woh use karo,
        // warna normal menu dikhaao
        if (startChoice != 0) {
            choice = startChoice;
            startChoice = 0; 
        } else {
            showLinkedListMenu();
            cin >> choice;
        }

        switch (choice) {

         //singly linked list options
            case 1: {
                initSingly(L1, "L1-Raw");
                initSingly(L2, "L2-Verified");
                initSingly(L3, "L3-Anomaly");
                singlyReady = true;
                cout << "[OK] Singly lists ready." << endl;
                break;
            }

            case 2: {
                if (!singlyReady) { cout << "Initialize singly lists first (option 1).\n"; break; }
                int zone;
                float temp, smoke, hum;
                cout << "Enter Zone ID: ";       cin >> zone;
                cout << "Enter Temperature(C): "; cin >> temp;
                cout << "Enter Smoke level: ";    cin >> smoke;
                cout << "Enter Humidity(%): ";    cin >> hum;
                ForestEvent e = makeEvent(zone, globalTime++, temp, smoke, hum, "RAW");
                insertSingly(L1, e);
                break;
            }

            case 3: {
                if (!singlyReady) { cout << "Initialize singly lists first.\n"; break; }
                verifyAndFilter(L1, L2, L3);
                break;
            }

            case 4: {
                if (!singlyReady) { cout << "Initialize singly lists first.\n"; break; }
                traverseSingly(L1);
                break;
            }

            case 5: {
                if (!singlyReady) { cout << "Initialize singly lists first.\n"; break; }
                traverseSingly(L2);
                break;
            }

            case 6: {
                if (!singlyReady) { cout << "Initialize singly lists first.\n"; break; }
                traverseSingly(L3);
                break;
            }

    //doubly linked list options
            case 7: {
                initDoubly(L4, "L4-ForwardChain");
                initDoubly(L5, "L5-BackwardChain");
                initDoubly(L6, "L6-SyncChain");
                doublyReady = true;
                cout << "[OK] Doubly lists ready." << endl;
                break;
            }

            case 8: {
                if (!doublyReady) { cout << "Initialize doubly lists first (option 7).\n"; break; }
                int zone, listChoice;
                float temp, smoke, hum;
                cout << "Add to which list? 4=L4  5=L5  6=L6 : "; cin >> listChoice;
                cout << "Enter Zone ID: ";        cin >> zone;
                cout << "Enter Temperature(C): "; cin >> temp;
                cout << "Enter Smoke: ";           cin >> smoke;
                cout << "Enter Humidity: ";        cin >> hum;
                ForestEvent e = makeEvent(zone, globalTime++, temp, smoke, hum, "VERIFIED");
                if      (listChoice == 4) insertDoubly(L4, e);
                else if (listChoice == 5) insertDoubly(L5, e);
                else if (listChoice == 6) insertDoubly(L6, e);
                else cout << "Invalid choice." << endl;
                break;
            }

            case 9: {
                if (!doublyReady) { cout << "Initialize doubly lists first.\n"; break; }
                traverseDoublyForward(L4);
                break;
            }

            case 10: {
                if (!doublyReady) { cout << "Initialize doubly lists first.\n"; break; }
                traverseDoublyBackward(L5);
                break;
            }

            case 11: {
                if (!doublyReady) { cout << "Initialize doubly lists first.\n"; break; }
                int t; float newT;
                cout << "Enter TimeStamp to correct in L4: "; cin >> t;
                cout << "Enter new Temperature: ";            cin >> newT;
                forwardCorrection(L4, t, newT);
                break;
            }

            case 12: {
                if (!doublyReady) { cout << "Initialize doubly lists first.\n"; break; }
                int t; float newT;
                cout << "Enter TimeStamp to correct in L5: "; cin >> t;
                cout << "Enter new Temperature: ";             cin >> newT;
                backwardCorrection(L5, t, newT);
                break;
            }

            case 13: {
                if (!doublyReady) { cout << "Initialize doubly lists first.\n"; break; }
                float globalTemp;
                cout << "Enter global sync temperature: "; cin >> globalTemp;
                syncAllStates(L6, globalTemp);
                break;
            }

            case 14: {
                if (!doublyReady) { cout << "Initialize doubly lists first.\n"; break; }
                restoreLastStable(L4);
                break;
            }
 //circular linked list options

            case 15: {
                initCircular(L7,  "L7-LocalLoop");
                initCircular(L8,  "L8-SystemLoop");
                initCircular(L9,  "L9-EmergencyLoop");
                initCircular(L10, "L10-StabilityLoop");
                circularReady = true;
                cout << "[OK] Circular lists ready." << endl;
                break;
            }

            case 16: {
                if (!circularReady) { cout << "Initialize circular lists first (option 15).\n"; break; }
                int zone, listChoice;
                float temp, smoke, hum;
                cout << "Add to: 7=L7(local) 8=L8(system) 9=L9(emergency) 10=L10(stability): ";
                cin >> listChoice;
                cout << "Enter Zone ID: ";        cin >> zone;
                cout << "Enter Temperature(C): "; cin >> temp;
                cout << "Enter Smoke: ";           cin >> smoke;
                cout << "Enter Humidity: ";        cin >> hum;
                ForestEvent e = makeEvent(zone, globalTime++, temp, smoke, hum, "MONITORING");
                if      (listChoice == 7)  insertCircular(L7, e);
                else if (listChoice == 8)  insertCircular(L8, e);
                else if (listChoice == 9)  insertCircular(L9, e);
                else if (listChoice == 10) insertCircular(L10, e);
                else cout << "Invalid." << endl;
                break;
            }

            case 17: {
                if (!circularReady) { cout << "Initialize circular lists first.\n"; break; }
                int cycles;
                cout << "How many monitoring cycles for L7? "; cin >> cycles;
                traverseCircular(L7, cycles);
                break;
            }

            case 18: {
                if (!circularReady) { cout << "Initialize circular lists first.\n"; break; }
                int cycles;
                cout << "How many cycles for L8 system-wide? "; cin >> cycles;
                traverseCircular(L8, cycles);
                break;
            }

            case 19: {
                if (!circularReady) { cout << "Initialize circular lists first.\n"; break; }
                emergencyMonitor(L9);
                break;
            }

            case 20: {
                if (!circularReady) { cout << "Initialize circular lists first.\n"; break; }
                stabilityMonitor(L10);
                break;
            }

            case 0:
                // Free all memory before exiting
                clearSingly(L1); clearSingly(L2); clearSingly(L3);
                clearDoubly(L4); clearDoubly(L5); clearDoubly(L6);
                clearCircular(L7); clearCircular(L8);
                clearCircular(L9); clearCircular(L10);
                cout << "Returning to Main Menu..." << endl;
                break;

            default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 0);
}