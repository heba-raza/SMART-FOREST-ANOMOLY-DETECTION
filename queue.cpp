#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;
const int MAX_QUEUE_SIZE = 100;   

// Priority levels for Q3 (higher number = more urgent)
const int PRIORITY_LOW      = 1; //routine check
const int PRIORITY_MEDIUM   = 2; //surveillance update
const int PRIORITY_HIGH     = 3; //fire warning
const int PRIORITY_CRITICAL = 4; //active fire / emergency

struct ForestTask {
    int    taskID;         
    int    zoneID;        
    string taskType;       
    float  temperature;    
    float  smoke;       
    float  humidity;       
    float  windSpeed;      
    int    priority;      
    bool   isPaused;       
    string status;        
// Score = 0.4*fire + 0.3*smoke + 0.3*temp 
float  decisionScore;};
int globalTaskID = 1;


//FIFO used for routine monitoring in Q1 and surveillance in Q2
//simple FIFO queue using circular array
struct FifoQueue {
    ForestTask tasks[MAX_QUEUE_SIZE];
    int        front;    
    int        rear;   
    int        count;    
    string     name;};

// Time Complexity: O(1)
void initFifo(FifoQueue &q, string qName) {
    q.front = 0;
    q.rear  = 0;
    q.count = 0;
    q.name  = qName;
    cout << "[" << qName << "] Initialized (empty FIFO queue)." << endl;}

bool enqueueFifo(FifoQueue &q, ForestTask task) {
    if (q.count >= MAX_QUEUE_SIZE) {
        cout << "[" << q.name << "] FULL! Cannot add task." << endl;
        return false;}

    task.status = "PENDING";
    q.tasks[q.rear] = task;
    q.rear  = (q.rear + 1) % MAX_QUEUE_SIZE;  // circular wrap-around
    q.count++;

    cout << "[" << q.name << "] Task #" << task.taskID
         << " enqueued -> Zone:" << task.zoneID
         << " Type:" << task.taskType
         << " Temp:" << task.temperature << "C"
         << " Smoke:" << task.smoke << endl;
    return true;}

// Time Complexity: O(1)
bool dequeueFifo(FifoQueue &q, ForestTask &result) {
    if (q.count == 0) {
        cout << "[" << q.name << "] EMPTY! No tasks to process." << endl;
        return false;}

    result = q.tasks[q.front];
    result.status = "DONE";
    q.front = (q.front + 1) % MAX_QUEUE_SIZE;  // circular wrap
    q.count--;

    cout << "[" << q.name << "] Task #" << result.taskID
         << " dequeued and processed -> Zone:" << result.zoneID
         << " Temp:" << result.temperature << "C" << endl;
    return true;}

// Time Complexity: O(1)
void peekFifo(const FifoQueue &q) {
    if (q.count == 0) {
        cout << "[" << q.name << "] Queue is empty." << endl;
        return; }
    const ForestTask &t = q.tasks[q.front];
    cout << "[" << q.name << "] Next task -> #" << t.taskID
         << " Zone:" << t.zoneID
         << " Type:" << t.taskType
         << " Temp:" << t.temperature << "C" << endl;}

// Time Complexity: O(n)
void displayFifo(const FifoQueue &q) {
    if (q.count == 0) {
        cout << "[" << q.name << "] Queue is empty." << endl;
        return;}

    cout << "\n--- " << q.name << " (Tasks: " << q.count << ") ---" << endl;
    cout<<left<<setw(8)<<"TaskID"<<setw(8)<<"Zone"<<setw(16)<<"Type"<<setw(10)<<"Temp(C)"<<setw(10)<<"Smoke"<<setw(10)<<"Humidity"<<setw(10)<<"Status"<<endl;
    cout << string(72, '-')<<endl;

    for (int i = 0; i < q.count; i++) {
        int idx = (q.front + i) % MAX_QUEUE_SIZE;
        const ForestTask &t = q.tasks[idx];
        cout <<left<<setw(8)<<t.taskID<<setw(8)<<t.zoneID<<setw(16)<<t.taskType<<setw(10)<<t.temperature<<setw(10)<<t.smoke<<setw(10)<<t.humidity<<setw(10)<<t.status<<endl;}}

// Paused tasks stay in queue but are skipped during processing
// Time Complexity: O(n)
void pauseTask(FifoQueue &q, int taskID) {
    for (int i=0; i<q.count; i++) {
        int idx=(q.front+i)%MAX_QUEUE_SIZE;
        if (q.tasks[idx].taskID == taskID) {
            q.tasks[idx].isPaused = true;
            q.tasks[idx].status   = "PAUSED";
            cout<<"[" << q.name << "] Task #" << taskID << " PAUSED." << endl;
            return;}}
    cout << "[" << q.name << "] Task #" << taskID << " not found." << endl;}

// Time Complexity: O(n)
void resumeTask(FifoQueue &q, int taskID) {
    for (int i = 0; i < q.count; i++) {
        int idx = (q.front + i) % MAX_QUEUE_SIZE;
        if (q.tasks[idx].taskID == taskID) {
            q.tasks[idx].isPaused = false;
            q.tasks[idx].status   = "PENDING";
            cout << "[" << q.name << "] Task #" << taskID << " RESUMED." << endl;
            return;}}
    cout << "[" << q.name << "] Task #" << taskID << " not found." << endl;}


// Dequeues all tasks, skips paused ones Time Complexity: O(n)
void processAllFifo(FifoQueue &q) {
    if (q.count == 0) {
        cout << "[" << q.name << "] No tasks to process." << endl;
        return;}

    cout << "\n--- Processing all tasks in " << q.name << " ---" << endl;
    int processed = 0, skipped = 0;

    int total = q.count;
    for (int i = 0; i < total; i++) {
        ForestTask task;
        if (!dequeueFifo(q, task)) break;
        if (task.isPaused) {
            cout << "  [SKIP] Task #" << task.taskID << " is PAUSED." << endl;
            // Re-enqueue paused tasks they stay in queue
            task.status = "PAUSED";
            enqueueFifo(q, task);
            skipped++;}
             else {
            cout << "  [DONE] Task #" << task.taskID
                 << " Zone:" << task.zoneID
                 << " -> Processed successfully." << endl;
            processed++;}}
    cout << "  Processed:" << processed << "  Skipped(paused):" << skipped << endl;}


// Q3-emergency response, higher priority tasks are always processed first
struct PriorityQueue {
    ForestTask tasks[MAX_QUEUE_SIZE];
    int        count; 
    string     name; };

// Time Complexity: O(1)
void initPriority(PriorityQueue &pq, string qName) {
    pq.count = 0;
    pq.name  = qName;
    cout << "[" << qName << "] Initialized (empty priority queue)." << endl;}


//if same priority, newer task goes behind (FIFO within same level).
//time Complexity: O(n) as it must find correct position
void enqueuePriority(PriorityQueue &pq, ForestTask task) {
    if (pq.count >= MAX_QUEUE_SIZE) {
        cout << "[" << pq.name << "] FULL! Cannot add emergency task." << endl;
        return;}  task.status = "PENDING";

    //insert before first task with lower priority
    int pos = pq.count; 
    for (int i = 0; i < pq.count; i++) {
        if (task.priority > pq.tasks[i].priority) {
            pos = i;
            break;}}

    for (int i = pq.count; i > pos; i--)
        pq.tasks[i] = pq.tasks[i-1];
    pq.tasks[pos] = task;
    pq.count++;
    string priorityLabel;
    if  (task.priority == PRIORITY_CRITICAL) priorityLabel = "CRITICAL";
    else if (task.priority == PRIORITY_HIGH)     priorityLabel = "HIGH";
    else if (task.priority == PRIORITY_MEDIUM)   priorityLabel = "MEDIUM";
    else priorityLabel = "LOW";

    cout<<"["<<pq.name<<"] Emergency Task #"<<task.taskID<<" inserted at position "<<pos+1<<
    " -> Priority:"<<priorityLabel<<" Zone:"<<task.zoneID<<" Temp:"<<task.temperature<<"C"<<endl;}

// most crirtical task always comes out first and have Time Complexity: O(1) as the highest priority is always at front 
bool dequeuePriority(PriorityQueue &pq, ForestTask &result) {
    if (pq.count == 0) {
        cout << "[" << pq.name << "] EMPTY! No emergency tasks." << endl;
        return false;}
    result = pq.tasks[0];
    result.status = "DONE";

    for (int i = 0; i < pq.count - 1; i++)
        pq.tasks[i] = pq.tasks[i+1];
    pq.count--;

    cout << "[" << pq.name << "] CRITICAL Task #" << result.taskID<<" processed -> Zone:"<<result.zoneID
         <<" Priority:"<<result.priority<<" Temp:"<<result.temperature<<"C"<<endl;return true;}

//used when situation changes for example if fire worsens with time complexity: O(n)
void switchPriority(PriorityQueue &pq, int taskID, int newPriority) {
  
    ForestTask found;
    bool foundFlag = false;

    for (int i = 0; i < pq.count; i++) {
        if (pq.tasks[i].taskID == taskID) {
            found=pq.tasks[i];
            foundFlag=true;
            for (int j = i; j < pq.count - 1; j++)
                pq.tasks[j] = pq.tasks[j+1];
            pq.count--;
            break;}}

    if (!foundFlag) {
        cout << "[" << pq.name << "] Task #" << taskID << " not found." << endl;
        return;}

    int oldPriority=found.priority;
    found.priority=newPriority;

    // re insert at correct priority position
    enqueuePriority(pq, found);

    cout<<"["<<pq.name<<"] Task #"<<taskID<<" priority changed: "<<oldPriority<< " -> " << newPriority << endl;}

// Time Complexity: O(n)
void displayPriority(const PriorityQueue &pq) {
    if (pq.count == 0) {
        cout<<"[" << pq.name<<"] Queue is empty."<<endl;
        return;}

    cout << "\n--- " << pq.name << " (Tasks: " << pq.count << ") ---" << endl;
    cout<<left<<setw(8)<<"Pos"<<setw(8)<<"TaskID"<<setw(8)<<"Zone"<<setw(12)<<"Priority"<<setw(12)<<"Type"
         <<setw(10)<<"Temp(C)"<<setw(10)<<"Smoke"<<setw(10)<<"Status"<<endl; cout<<string(78, '-')<<endl;

    for (int i = 0; i < pq.count; i++) {
        const ForestTask &t = pq.tasks[i];
        string pLabel;
        if      (t.priority == PRIORITY_CRITICAL) pLabel = "CRITICAL";
        else if (t.priority == PRIORITY_HIGH)     pLabel = "HIGH";
        else if (t.priority == PRIORITY_MEDIUM)   pLabel = "MEDIUM";
        else  pLabel = "LOW";

        cout <<left<<setw(8)<<i+1<<setw(8)<<t.taskID<<setw(8)<<t.zoneID<<setw(12)<<pLabel
             <<setw(12)<<t.taskType<<setw(10)<<t.temperature<<setw(10)<<t.smoke<<setw(10)<<t.status<<endl;}}

// Time Complexity: O(n)
void processAllPriority(PriorityQueue &pq) {
    if (pq.count == 0) {
        cout << "[" << pq.name << "] No tasks to process." << endl;
        return;}
    cout << "\n--- Processing " << pq.name << " (Highest Priority First) ---" << endl;
    int processed = 0;
    while (pq.count > 0) {
        ForestTask task;
        dequeuePriority(pq, task);
        processed++;}
    cout << "  Total processed: " << processed << " emergency tasks." << endl;}

//Q4 — MULTI-FACTOR DECISION QUEUE require multiple sensor inputs combined.
//Decision Score = 0.4*fire + 0.3*smoke + 0.3*temperature
//   If score > 0.6 -> trigger emergency action


struct DecisionQueue {
    ForestTask tasks[MAX_QUEUE_SIZE];
    int        front;
    int        rear;
    int        count;
    string     name;};

// ----- Decision Queue: Initialize -----
void initDecision(DecisionQueue &dq, string qName) {
    dq.front = 0;
    dq.rear  = 0;
    dq.count = 0;
    dq.name  = qName;
    cout << "[" << qName << "] Initialized (empty decision queue)." << endl;}


// Score = 0.4*(temp/100) + 0.3*(smoke/100) + 0.3*(wind/50)
// Normalizes inputs to 0-1 range before scoring with time complexity: O(1)
float computeDecisionScore(float temp, float smoke, float wind) {
    float normTemp  = temp  / 100.0f;  // normalize: 100C = max
    float normSmoke = smoke / 100.0f;  // normalize: 100 = max
    float normWind  = wind  / 50.0f;   // normalize: 50km/h = max

    if (normTemp  > 1.0f) normTemp  = 1.0f;
    if (normSmoke > 1.0f) normSmoke = 1.0f;
    if (normWind  > 1.0f) normWind  = 1.0f;
    float score = 0.4f * normTemp + 0.3f * normSmoke + 0.3f * normWind;
    return score;}


// Time Complexity: O(1)
bool enqueueDecision(DecisionQueue &dq, ForestTask task) {
    if (dq.count >= MAX_QUEUE_SIZE) {
        cout << "[" << dq.name << "] FULL!" << endl; return false;}

    // Compute score from all sensor inputs combined
    task.decisionScore = computeDecisionScore(
        task.temperature, task.smoke, task.windSpeed);
    task.status = "PENDING";

    dq.tasks[dq.rear] = task;
    dq.rear  = (dq.rear + 1) % MAX_QUEUE_SIZE;
    dq.count++;

    cout <<"[" << dq.name << "] Decision Task #" << task.taskID
         <<" enqueued -> Zone:"<<task.zoneID<<" Temp:" <<task.temperature<<" Smoke:"<<task.smoke
         <<" Wind:" <<task.windSpeed<<" Score:"<<fixed<<setprecision(2)<<task.decisionScore<<endl;
    return true;}

// Time Complexity: O(1)
bool dequeueDecision(DecisionQueue &dq, ForestTask &result) {
    if (dq.count == 0) {
        cout << "[" << dq.name << "] EMPTY! No decision tasks." << endl;
        return false;}

    result = dq.tasks[dq.front];
    result.status = "DONE";
    dq.front = (dq.front + 1) % MAX_QUEUE_SIZE;
    dq.count--;

    cout <<"\n[" << dq.name << "] Evaluating Task #" << result.taskID<<" Zone:"<<result.zoneID<<endl;
    cout <<"  Inputs  -> Temp:"<<result.temperature<<"C  Smoke:"<<result.smoke<<"  Wind:"<<result.windSpeed<< "km/h" << endl;
    cout<<"  Score   -> "<<fixed<<setprecision(3) << result.decisionScore << endl;

    if (result.decisionScore > 0.6f) {
        cout<<"  DECISION -> *** EMERGENCY ACTION TRIGGERED! ***" << endl;
        cout<<"             Score " << result.decisionScore<<" > 0.6 threshold" << endl;} 
        else {cout<<"  DECISION -> Normal monitoring. Score below threshold." << endl;}
    return true;}

// Time Complexity: O(n)
void processAllDecision(DecisionQueue &dq) {
    if (dq.count == 0) {
        cout << "[" << dq.name << "] No decision tasks to process." << endl;
        return;    }

    cout << "\n--- Processing all tasks in " << dq.name << " ---" << endl;
    int emergencies = 0;
    int normal      = 0;

    while (dq.count > 0) {
        ForestTask result;
        dequeueDecision(dq, result);
        if (result.decisionScore > 0.6f) emergencies++;
        else                              normal++;    }

    cout << "\n  === Decision Summary ===" << endl;
    cout << "  Emergency actions: " << emergencies << endl;
    cout << "  Normal monitoring: " << normal      << endl;}


void displayDecision(const DecisionQueue &dq) {
    if (dq.count == 0) {
        cout << "[" << dq.name << "] Queue is empty." << endl;
        return;}

    cout << "\n--- " << dq.name << " (Tasks: " << dq.count << ") ---" << endl;
    cout << left
         <<setw(8)<<"TaskID"<<setw(8)<<"Zone"
         <<setw(10)<<"Temp(C)"<<setw(10)<<"Smoke"<<setw(10)<<"Wind"<<setw(10)<<"Score"<<setw(12)<<"Decision"<<setw(10)<<"Status" << endl;cout<<string(78, '-') << endl;

    for (int i = 0; i < dq.count; i++) {
        int idx = (dq.front + i) % MAX_QUEUE_SIZE;
        const ForestTask &t = dq.tasks[idx];
        string decision = (t.decisionScore > 0.6f) ? "EMERGENCY" : "NORMAL";

        cout <<left<<setw(8)<<t.taskID<<setw(8)<<t.zoneID<<setw(10)<<t.temperature<<setw(10)<<t.smoke<<setw(10)<<t.windSpeed
             <<setw(10)<<fixed << setprecision(2) << t.decisionScore<<setw(12)<<decision<<setw(10)<<t.status << endl;}}


// LOAD BALANCING
// When Q1 gets too full, move half its tasks to Q2
// Time Complexity: O(n)

void loadBalance(FifoQueue &Q1, FifoQueue &Q2) {
    cout << "\n--- Load Balancing: Q1 -> Q2 ---" << endl;
    cout << "Q1 current size: " << Q1.count << endl;
    cout << "Q2 current size: " << Q2.count << endl;

    if (Q1.count <= 2) {
        cout << "Q1 load is low. No balancing needed." << endl;
        return;    }

    // Move half of Q1's tasks to Q2
    int toMove = Q1.count / 2;
    int moved  = 0;

    for (int i = 0; i < toMove; i++) {
        ForestTask task;
        if (dequeueFifo(Q1, task)) {
            task.taskType = "SURVEILLANCE";  // reassign to Q2 type
            enqueueFifo(Q2, task);
            moved++;}}

    cout << "  Moved " << moved << " tasks from Q1 to Q2." << endl;
    cout << "  Q1 new size: " << Q1.count << endl;
    cout << "  Q2 new size: " << Q2.count << endl;}

// HELPER: Build a ForestTask quickly
ForestTask makeTask(int zone, string type, float temp,
                    float smoke, float humidity,
                    float wind = 0.0, int priority = PRIORITY_LOW) {
    ForestTask t;
    t.taskID       = globalTaskID++;
    t.zoneID       = zone;
    t.taskType     = type;
    t.temperature  = temp;
    t.smoke        = smoke;
    t.humidity     = humidity;
    t.windSpeed    = wind;
    t.priority     = priority;
    t.isPaused     = false;
    t.status       = "PENDING";
    t.decisionScore = 0.0f;
    return t;
}

void showQueueMenu() {
    cout << "\n========================================" << endl;
    cout << "   QUEUE MODULE MENU" << endl;
    cout << "========================================" << endl;
    cout << " -- Q1: ROUTINE MONITORING QUEUE --" << endl;
    cout << " 1. Add Routine Task (Q1)" << endl;
    cout << " 2. Process Next Routine Task (Q1)" << endl;
    cout << " 3. Process ALL Routine Tasks (Q1)" << endl;
    cout << " 4. Display Q1" << endl;
    cout << " 5. Peek at Next Q1 Task" << endl;
    cout << " -- Q2: SURVEILLANCE QUEUE --" << endl;
    cout << " 6. Add Surveillance Task (Q2)" << endl;
    cout << " 7. Process Next Surveillance Task (Q2)" << endl;
    cout << " 8. Process ALL Surveillance Tasks (Q2)" << endl;
    cout << " 9. Display Q2" << endl;
    cout << " -- Q3: EMERGENCY PRIORITY QUEUE --" << endl;
    cout << "10. Add Emergency Task (Q3) with Priority" << endl;
    cout << "11. Process Next Emergency Task (Q3)" << endl;
    cout << "12. Process ALL Emergency Tasks (Q3)" << endl;
    cout << "13. Display Q3" << endl;
    cout << "14. Switch Task Priority (Q3)" << endl;
    cout << " -- Q4: MULTI-FACTOR DECISION QUEUE --" << endl;
    cout << "15. Add Decision Task (Q4 - temp+smoke+wind)" << endl;
    cout << "16. Evaluate Next Decision Task (Q4)" << endl;
    cout << "17. Evaluate ALL Decision Tasks (Q4)" << endl;
    cout << "18. Display Q4" << endl;
    cout << " -- ADVANCED --" << endl;
    cout << "19. Pause a Task (Q1 or Q2)" << endl;
    cout << "20. Resume a Task (Q1 or Q2)" << endl;
    cout << "21. Load Balance (Q1 -> Q2)" << endl;
    cout << "22. View All Queues Summary" << endl;
    cout << " 0. Back to Main Menu" << endl;
    cout << "========================================" << endl;
    cout << "Enter choice: ";
}

void showAllQueuesSummary(const FifoQueue &Q1, const FifoQueue &Q2,
                          const PriorityQueue &Q3, const DecisionQueue &Q4) {
    cout << "\n========= QUEUE SUMMARY =========" << endl;
    cout << left<<setw(30) << "Queue"<<setw(10)<<"Type"<<setw(10)<<"Tasks"<<endl;cout<<string(50, '-')<<endl;
         cout<<left<<setw(30)<<"Q1 - Routine Monitoring"<< setw(10) << "FIFO" << setw(10) << Q1.count << endl;
    cout << left << setw(30) << "Q2 - Surveillance"<< setw(10) << "FIFO" << setw(10) << Q2.count << endl;
    cout << left << setw(30) << "Q3 - Emergency Response"<< setw(10) << "PRIORITY" << setw(10) << Q3.count << endl;
    cout << left << setw(30) << "Q4 - Multi-Factor Decision"<< setw(10) << "FIFO+SCORE" << setw(10) << Q4.count << endl;
    cout<<string(50, '-') << endl;
    int total=Q1.count + Q2.count + Q3.count + Q4.count;
    cout<<left << setw(30) << "TOTAL PENDING TASKS"<< setw(10) << "" << setw(10) << total << endl;}

// startChoice: agar 0 se alag ho toh seedha woh option chalega
void runQueueModule(int startChoice) {
    // Create all 4 queues
    FifoQueue     Q1, Q2;
    PriorityQueue Q3;
    DecisionQueue Q4;
    cout << "\n>>> Initializing Queue Module...\n" << endl;
    initFifo(Q1,     "Q1-Routine");
    initFifo(Q2,     "Q2-Surveillance");
    initPriority(Q3, "Q3-Emergency");
    initDecision(Q4, "Q4-Decision");
    cout << "\n[ALL QUEUES READY]\n" << endl;
    int choice;
    do {
        // Agar startChoice diya gaya hai toh seedha woh use karo warna normal menu 
        if (startChoice != 0) {
            choice = startChoice;
            startChoice = 0;  // sirf ek baar use hoga, phir normal menu
             }else {
            showQueueMenu();
            cin>>choice;}

        switch(choice) {
            case 1: {
                int zone; float temp, smoke, hum;
                cout << "Zone: ";        cin >> zone;
                cout << "Temp(C): ";     cin >> temp;
                cout << "Smoke(0-100): "; cin >> smoke;
                cout << "Humidity(%): "; cin >> hum;
                ForestTask t = makeTask(zone, "ROUTINE", temp, smoke, hum);
                enqueueFifo(Q1, t);
                break;}
            case 2: {
                ForestTask result;
                dequeueFifo(Q1, result);
                break;}
            case 3: processAllFifo(Q1); break;
            case 4: displayFifo(Q1);    break;
            case 5: peekFifo(Q1);       break;
            case 6: {
                int zone; float temp, smoke, hum;
                cout << "Zone: ";        cin >> zone;
                cout << "Temp(C): ";     cin >> temp;
                cout << "Smoke(0-100): "; cin >> smoke;
                cout << "Humidity(%): "; cin >> hum;
                ForestTask t = makeTask(zone, "SURVEILLANCE", temp, smoke, hum);
                enqueueFifo(Q2, t); break;}
            case 7: {
                ForestTask result;
                dequeueFifo(Q2, result);  break;}
            case 8: processAllFifo(Q2); break;
            case 9: displayFifo(Q2);    break;
            case 10: {
                int zone, priority;
                float temp, smoke, hum;
                cout << "Zone: ";          cin >> zone;
                cout << "Temp(C): ";       cin >> temp;
                cout << "Smoke(0-100): ";  cin >> smoke;
                cout << "Humidity(%): ";   cin >> hum;
                cout << "Priority (1=LOW 2=MED 3=HIGH 4=CRITICAL): ";
                cin >> priority;
                if (priority < 1) priority = 1;
                if (priority > 4) priority = 4;
                ForestTask t = makeTask(zone, "EMERGENCY", temp, smoke, hum, 0.0, priority);
                enqueuePriority(Q3, t);   break;}
            case 11: {
                ForestTask result;
                dequeuePriority(Q3, result);
                break;}
            case 12: processAllPriority(Q3); break;
            case 13: displayPriority(Q3);    break;
            case 14: {
                int taskID, newPri;
                cout << "Enter Task ID to change priority: "; cin >> taskID;
                cout << "New Priority (1=LOW 2=MED 3=HIGH 4=CRITICAL): ";
                cin >> newPri;
                if (newPri < 1) newPri = 1;
                if (newPri > 4) newPri = 4;
                switchPriority(Q3, taskID, newPri); break;}
            case 15: {
                int zone; float temp, smoke, hum, wind;
                cout << "Zone: ";          cin >> zone;
                cout << "Temp(C): ";       cin >> temp;
                cout << "Smoke(0-100): ";  cin >> smoke;
                cout << "Humidity(%): ";   cin >> hum;
                cout << "Wind(km/h): ";    cin >> wind;
                ForestTask t = makeTask(zone, "DECISION", temp, smoke, hum, wind);
                enqueueDecision(Q4, t); break;}    
            case 16: {
                ForestTask result;
                dequeueDecision(Q4, result);  break;}              
            case 17: processAllDecision(Q4); break;
            case 18: displayDecision(Q4);    break;
            case 19: {
                int qChoice, taskID;
                cout << "Which queue? (1=Q1, 2=Q2): "; cin >> qChoice;
                cout << "Enter Task ID to pause: ";     cin >> taskID;
                if (qChoice == 1) pauseTask(Q1, taskID);
                else              pauseTask(Q2, taskID); 
                break;}
                case 20: {
                int qChoice, taskID;
                cout << "Which queue? (1=Q1, 2=Q2): "; cin >> qChoice;
                cout << "Enter Task ID to resume: ";    cin >> taskID;
                if (qChoice == 1) resumeTask(Q1, taskID);
                else              resumeTask(Q2, taskID); 
                break;}
            case 21: loadBalance(Q1, Q2); break;
            case 22: showAllQueuesSummary(Q1, Q2, Q3, Q4); break;
            case 0:
                cout << "Returning to Main Menu..." << endl;
                break;
            default:
                cout << "Invalid choice. Try again." << endl;}}while (choice != 0);}