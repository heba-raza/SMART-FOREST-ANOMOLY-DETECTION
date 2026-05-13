

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int H1_SIZE    = 13;   
const int H2_SIZE    = 13; 
const int H3_SIZE    = 5; 
const int EMPTY_KEY  = -1;


struct ZoneRecord {
    int    zoneID;        
    float  temperature; 
    float  smoke;         
    float  humidity;      
    float  fireLevel;    
    string status;      
    bool   isOccupied;   
};

// Empty/blank record initializer
ZoneRecord emptyRecord() {
    ZoneRecord r;
    r.zoneID     = EMPTY_KEY;
    r.temperature = 0.0f;
    r.smoke       = 0.0f;
    r.humidity    = 0.0f;
    r.fireLevel   = 0.0f;
    r.status      = "EMPTY";
    r.isOccupied  = false;
    return r;
}


string calcStatus(float temp, float smoke, float humidity)
{
    if (temp > 60 || smoke > 80)
        return "ON_FIRE";

    if (temp > 45 || smoke > 60)
        return "DANGER";

    if (temp > 45 && smoke > 70 && humidity < 25)
        return "HIGH_RISK";

    if (temp > 35 || smoke > 30)
        return "WARNING";

    return "SAFE";
}



int hashFunction(int key, int tableSize) {
    return key % tableSize;
}

// Double hash (secondary probe step to avoid clustering)
// Used in H1 open addressing as fallback Formula: step = 1 + (key % (tableSize - 1))
int doubleHash(int key, int tableSize) {
    return 1 + (key % (tableSize - 1));
}



//   H1 — PRIMARY INDEX HASH TABLE
//   Uses open addressing with linear probing for collisions.
//   Direct access: ZoneID -> sensor data in O(1)
struct H1Table {
    ZoneRecord slots[H1_SIZE];  
    int        count;          
    int        collisions;     
};

// Time Complexity: O(n)
void initH1(H1Table &H1) {
    H1.count      = 0;
    H1.collisions = 0;
    for (int i = 0; i < H1_SIZE; i++)
        H1.slots[i] = emptyRecord();
    cout << "[H1] Primary Index Table initialized."
         << " Size=" << H1_SIZE << endl;}

// ----- H1: Insert zone record -----
//  Compute index = zoneID % H1_SIZE
// Time Complexity: O(1) average, O(n) worst case
bool insertH1(H1Table &H1, ZoneRecord record) {
    if (H1.count >= H1_SIZE) {
        cout << "[H1] Table is FULL! Cannot insert Zone " << record.zoneID << endl;
        return false;
    }

    int index    = hashFunction(record.zoneID, H1_SIZE);
    int original = index;

    cout << "[H1] Inserting Zone" << record.zoneID
         << " -> Hash Index = " << record.zoneID << " % " << H1_SIZE
         << " = " << index;

    // Linear probing: find next empty slot
    int probe = 0;
    while (H1.slots[index].isOccupied &&
           H1.slots[index].zoneID != record.zoneID) {
        H1.collisions++;
        probe++;
        index = (original + probe) % H1_SIZE;  // move to next slot
        if (probe >= H1_SIZE) {
            cout << "\n[H1] ERROR: No empty slot found!" << endl;
            return false;} }

    if (probe > 0)
        cout << "  [COLLISION -> resolved at slot " << index << "]";
    cout << endl;

    record.isOccupied  = true;
    record.status      = calcStatus(record.temperature, record.smoke, record.humidity);
    H1.slots[index]    = record;
    H1.count++;

    cout << "[H1] Zone" << record.zoneID
         << " stored at slot[" << index << "]"
         << " Temp:" << record.temperature
         << " Smoke:" << record.smoke
         << " Status:" << record.status << endl;
    return true;}


// Computes index directly, then probes if needed Time Complexity: O(1) average
bool searchH1(const H1Table &H1, int zoneID, ZoneRecord &result) {
    int index    = hashFunction(zoneID, H1_SIZE);
    int original = index;
    int probe    = 0;

    while (H1.slots[index].isOccupied) {
        if (H1.slots[index].zoneID == zoneID) {
            result = H1.slots[index];
            cout << "[H1] Zone" << zoneID
                 << " FOUND at slot[" << index << "]"
                 << " Temp:" << result.temperature
                 << " Smoke:" << result.smoke
                 << " Status:" << result.status << endl;
            return true;
        }
        probe++;
        index = (original + probe) % H1_SIZE;
        if (probe >= H1_SIZE) break; }

    cout << "[H1] Zone" << zoneID << " NOT FOUND in table." << endl;
    return false;}

//H1: Update existing record time Complexity: O(1) average
bool updateH1(H1Table &H1, int zoneID, float temp, float smoke, float humidity) {
    int index    = hashFunction(zoneID, H1_SIZE);
    int original = index;
    int probe    = 0;

    while (H1.slots[index].isOccupied) {
        if (H1.slots[index].zoneID == zoneID) {
            H1.slots[index].temperature = temp;
            H1.slots[index].smoke       = smoke;
            H1.slots[index].humidity    = humidity;
            H1.slots[index].status      = calcStatus(temp, smoke, humidity);
            cout << "[H1] Zone" << zoneID << " UPDATED at slot[" << index << "]"
                 << " Temp:" << temp << " Smoke:" << smoke
                 << " Status:" << H1.slots[index].status << endl;
            return true;
        }
        probe++;
        index = (original + probe) % H1_SIZE;
        if (probe >= H1_SIZE) break;
    }

    cout << "[H1] Zone" << zoneID << " not found for update." << endl;
    return false;}


// Marks slot as unoccupied (lazy deletion) Time Complexity: O(1) average
bool deleteH1(H1Table &H1, int zoneID) {
    int index    = hashFunction(zoneID, H1_SIZE);
    int original = index;
    int probe    = 0;

    while (H1.slots[index].isOccupied) {
        if (H1.slots[index].zoneID == zoneID) {
            H1.slots[index] = emptyRecord();
            H1.count--;
            cout << "[H1] Zone" << zoneID
                 << " DELETED from slot[" << index << "]" << endl;
            return true;}
        probe++;
        index = (original + probe) % H1_SIZE;
        if (probe >= H1_SIZE) break; }

    cout << "[H1] Zone" << zoneID << " not found for deletion." << endl;
    return false;}

// Time Complexity: O(n)
void displayH1(const H1Table &H1) {
    cout << "\n--- H1: Primary Index Table ---" << endl;
    cout << "Table Size: " << H1_SIZE
         << "  Entries: " << H1.count
         << "  Collisions: " << H1.collisions
         << "  Load Factor: "
         << fixed << setprecision(2)
         << (float)H1.count / H1_SIZE << endl;
    cout<<endl;
    cout<<left<<setw(7)<<"Slot"<<setw(8)<<"ZoneID"<<setw(10)<<"Temp(C)"<<setw(10)<<"Smoke"<<setw(12)<<"Humidity"<<setw(12)<<"Fire"<<setw(10) << "Status" << endl;
    cout<<string(69, '-') << endl;

    for (int i = 0; i < H1_SIZE; i++) {
        cout << left << setw(7) << i;
        if (!H1.slots[i].isOccupied) {
            cout <<setw(8) << "--"<<setw(10) << "--"<<setw(10) << "--"<<setw(12) << "--"<<setw(12) << "--"<<setw(10) << "[EMPTY]" << endl;
        } else {
            const ZoneRecord &r = H1.slots[i];
            cout << fixed << setprecision(1);
            cout <<left<<setw(8) << r.zoneID<<setw(10)<< r.temperature<<setw(10)<< r.smoke<<setw(12)<< r.humidity<<setw(12)<< r.fireLevel<<setw(10)<< r.status << endl;}}}


//   H2 — COLLISION HANDLING TABLE (SEPARATE CHAINING)
//   When two keys map to same index, store them in a chain.
struct ChainNode {
    ZoneRecord  data;
    ChainNode*  next;
};

struct H2Table {
    ChainNode* chains[H2_SIZE];  // each slot is head of a linked chain
    int        count;            // total records stored
    int        collisions;       // total collision count
};


// Time Complexity: O(n)
void initH2(H2Table &H2) {
    H2.count      = 0;
    H2.collisions = 0;
    for (int i = 0; i < H2_SIZE; i++)
        H2.chains[i] = nullptr;
    cout << "[H2] Collision Handling Table initialized."
         << " Size=" << H2_SIZE << " (Chaining method)" << endl;
}


// If slot is empty   -> create first node If slot is occupied -> prepend to chain (O(1))
// Time Complexity: O(1)
bool insertH2(H2Table &H2, ZoneRecord record) {
    int index = hashFunction(record.zoneID, H2_SIZE);

    cout << "[H2] Inserting Zone" << record.zoneID
         << " -> Index = " << record.zoneID << " % " << H2_SIZE
         << " = " << index;

    // Check if this slot already has entries (collision)
    if (H2.chains[index] != nullptr) {
        H2.collisions++;
        cout << "  [COLLISION at slot " << index
             << " -> chained]";
    }
    cout << endl;

    // Create new chain node and prepend to chain
    ChainNode* newNode = new ChainNode();
    record.isOccupied  = true;
    record.status      = calcStatus(record.temperature, record.smoke, record.humidity);
    newNode->data      = record;
    newNode->next      = H2.chains[index];  
    H2.chains[index]   = newNode;      
    H2.count++;

    cout << "[H2] Zone" << record.zoneID
         << " stored in chain at slot[" << index << "]"
         << "  Status:" << record.status << endl;
    return true;
}


// Time Complexity: O(k) where k = chain length at that index
bool searchH2(const H2Table &H2, int zoneID, ZoneRecord &result) {
    int index = hashFunction(zoneID, H2_SIZE);

    cout << "[H2] Searching Zone" << zoneID
         << " at index " << index << "..." << endl;

    ChainNode* curr = H2.chains[index];
    int steps = 0;

    while (curr != nullptr) {
        steps++;
        if (curr->data.zoneID == zoneID) {
            result = curr->data;
            cout << "[H2] Zone" << zoneID
                 << " FOUND in " << steps << " step(s)"
                 << " Temp:" << result.temperature
                 << " Status:" << result.status << endl;
            return true;
        }
        curr = curr->next;}

    cout << "[H2] Zone" << zoneID << " NOT FOUND." << endl;
    return false;
}

// Time Complexity: O(n)
void displayH2(const H2Table &H2) {
    cout << "\n--- H2: Collision Handling Table (Chaining) ---" << endl;
    cout << "Table Size: " << H2_SIZE
         << "  Entries: " << H2.count
         << "  Collisions: " << H2.collisions << endl << endl;

    for (int i = 0; i < H2_SIZE; i++) {
        cout << "Slot[" << setw(2) << i << "]: ";
        if (H2.chains[i] == nullptr) {
            cout << "EMPTY" << endl;
        } else {
            ChainNode* curr = H2.chains[i];
            while (curr != nullptr) {
                cout << "[Zone" << curr->data.zoneID
                     << " T:" << fixed << setprecision(1)
                     << curr->data.temperature
                     << " S:" << curr->data.smoke
                     << " " << curr->data.status << "]";
                if (curr->next != nullptr) cout << " -> ";
                curr = curr->next;
            }
            cout << " -> NULL" << endl;}}}


// Time Complexity: O(k)
bool deleteH2(H2Table &H2, int zoneID) {
    int index = hashFunction(zoneID, H2_SIZE);

    ChainNode* curr = H2.chains[index];
    ChainNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->data.zoneID == zoneID) {
            if (prev == nullptr)
                H2.chains[index] = curr->next;  // remove head
            else
                prev->next = curr->next;         // skip this node
            delete curr;
            H2.count--;
            cout << "[H2] Zone" << zoneID
                 << " DELETED from chain at slot[" << index << "]" << endl;
            return true;}
        prev = curr;
        curr = curr->next;}

    cout << "[H2] Zone" << zoneID << " not found for deletion." << endl;
    return false;}

void clearH2(H2Table &H2) {
    for (int i = 0; i < H2_SIZE; i++) {
        ChainNode* curr = H2.chains[i];
        while (curr != nullptr) {
            ChainNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        H2.chains[i] = nullptr;}
    H2.count      = 0;
    H2.collisions = 0;}


//   H3 — FAST RETRIEVAL CACHE
//   Stores the most recently accessed zone records and when a zone is accessed often, it stays in the cache so it can be retrieved instantly without re-hashing
//   Uses LRU (Least Recently Used) eviction policy i.e when cache is full, the oldest entry is replaced.
struct CacheEntry {
    ZoneRecord record;     
    int        accessCount; 
    bool       isValid;    
};

struct H3Cache {
    CacheEntry entries[H3_SIZE];  // fixed-size cache slots
    int        head;              // index of most recently used
    int        count;             // how many entries currently stored
    int        hits;              // total cache hits
    int        misses;            // total cache misses
};

// ----- H3: Initialize -----
// Time Complexity: O(n)
void initH3(H3Cache &H3) {
    H3.head   = 0;
    H3.count  = 0;
    H3.hits   = 0;
    H3.misses = 0;
    for (int i = 0; i < H3_SIZE; i++) {
        H3.entries[i].record      = emptyRecord();
        H3.entries[i].accessCount = 0;
        H3.entries[i].isValid     = false;
    }
    cout << "[H3] Fast Retrieval Cache initialized."
         << " Size=" << H3_SIZE << " (LRU policy)" << endl;
}
// Time Complexity: O(H3_SIZE) = O(1) since cache is fixed small size
bool searchH3(H3Cache &H3, int zoneID, ZoneRecord &result) {
    for (int i = 0; i < H3_SIZE; i++) {
        if (H3.entries[i].isValid &&
            H3.entries[i].record.zoneID == zoneID) {
            result = H3.entries[i].record;
            H3.entries[i].accessCount++;
            H3.hits++;
            cout << "[H3] CACHE HIT  Zone" << zoneID
                 << "  Temp:" << result.temperature
                 << "  Accessed " << H3.entries[i].accessCount
                 << " time(s)" << endl;
            return true;}}
    H3.misses++;
    cout << "[H3] CACHE MISS Zone" << zoneID
         << " not in cache." << endl;
    return false;}


// Time Complexity: O(H3_SIZE) = O(1)
void addToCache(H3Cache &H3, ZoneRecord record) {
    // First check: is zone already in cache? Update it.
    for (int i = 0; i < H3_SIZE; i++) {
        if (H3.entries[i].isValid &&
            H3.entries[i].record.zoneID == record.zoneID) {
            H3.entries[i].record      = record;
            H3.entries[i].accessCount++;
            cout << "[H3] Cache UPDATED Zone" << record.zoneID << endl;
            return;
        } }
    int targetSlot = -1;

    if (H3.count < H3_SIZE) {
        // Cache not full: use first empty slot
        for (int i = 0; i < H3_SIZE; i++) {
            if (!H3.entries[i].isValid) {
                targetSlot = i;
                break;}}
        H3.count++;
    } else {
        targetSlot = 0;
        for (int i = 1; i < H3_SIZE; i++)
            if (H3.entries[i].accessCount < H3.entries[targetSlot].accessCount)
                targetSlot = i;

        cout << "[H3] Cache FULL. Evicting Zone"
             << H3.entries[targetSlot].record.zoneID
             << " (accessed " << H3.entries[targetSlot].accessCount
             << " times)" << endl;}

    H3.entries[targetSlot].record      = record;
    H3.entries[targetSlot].accessCount = 1;
    H3.entries[targetSlot].isValid     = true;

    cout << "[H3] Zone" << record.zoneID
         << " added to cache slot[" << targetSlot << "]"
         << "  Temp:" << record.temperature
         << "  Status:" << record.status << endl;
}

void displayH3(const H3Cache &H3) {
    cout << "\n--- H3: Fast Retrieval Cache ---" << endl;
    cout << "Cache Size: " << H3_SIZE
         << "  Used: " << H3.count
         << "  Hits: " << H3.hits
         << "  Misses: " << H3.misses;

    int total = H3.hits + H3.misses;
    if (total > 0)
        cout << "  Hit Rate: "
             << fixed << setprecision(1)
             << (float)H3.hits / total * 100.0f << "%";
    cout << endl << endl;

    cout << left
         << setw(7)<<"Slot"
 << setw(8)<<"ZoneID" << setw(10)<<"Temp(C)"  << setw(10)<<"Smoke" << setw(12)<<"Humidity" << setw(10)<<"Status"<< setw(10)<<"Accesses" << endl;
    cout << string(67, '-') << endl;

    for (int i = 0; i < H3_SIZE; i++) {
        cout << left << setw(7) << i;
        if (!H3.entries[i].isValid) {
            cout << setw(8) << "--" << setw(42) << "--" << "[EMPTY]" << endl;
        } else {
            const ZoneRecord &r = H3.entries[i].record;
            cout << setw(8) << r.zoneID;
            cout << fixed << setprecision(1);
            cout << setw(10) << r.temperature
                 << setw(10) << r.smoke
                 << setw(12) << r.humidity
                 << setw(10) << r.status
                 << setw(10) << H3.entries[i].accessCount << endl;
        }}}


// Called when zone data changes — stale cache must be cleared Time Complexity: O(H3_SIZE) = O(1)
void invalidateCache(H3Cache &H3, int zoneID) {
    for (int i = 0; i < H3_SIZE; i++) {
        if (H3.entries[i].isValid &&
            H3.entries[i].record.zoneID == zoneID) {
            H3.entries[i] = {emptyRecord(), 0, false};
            H3.count--;
            cout << "[H3] Zone" << zoneID
                 << " EVICTED from cache (data changed)." << endl;
            return;
        } }
    cout << "[H3] Zone" << zoneID << " was not in cache." << endl;}


// INTEGRATED LOOKUP: H1 + H3 (Cache-Accelerated Access)
//Check H3 cache first (instant), If miss -> look in H1 table then Store result in H3 cache for next time

bool fastLookup(H1Table &H1, H3Cache &H3, int zoneID, ZoneRecord &result) {
    cout << "\n--- Fast Lookup for Zone" << zoneID << " ---" << endl;

    // Step 1: Try cache first
    if (searchH3(H3, zoneID, result)) {
        cout << "  Retrieved from CACHE (fast path)" << endl;
        return true;
    }

    // Step 2: Cache miss -> search H1
    cout << "  Cache miss -> Searching H1 primary table..." << endl;
    if (searchH1(H1, zoneID, result)) {
        // Step 3: Store in cache for future quick access
        addToCache(H3, result);
        cout << "  Retrieved from H1 + stored in cache" << endl;
        return true;
    }

    cout << "  Zone" << zoneID << " not found in H1 or cache." << endl;
    return false;
}

ZoneRecord makeRecord(int zoneID, float temp, float smoke, float humidity,
                      float fire = 0.0f) {
    ZoneRecord r;
    r.zoneID      = zoneID;
    r.temperature = temp;
    r.smoke       = smoke;
    r.humidity    = humidity;
    r.fireLevel   = fire;
    r.isOccupied  = true;
    r.status      = calcStatus(temp, smoke, humidity);
    return r;
}


void showHashMenu() {
    cout << "\n========================================" << endl;
    cout << "   HASH TABLE MODULE MENU" << endl;
    cout << "========================================" << endl;
    cout << " -- H1: PRIMARY INDEX TABLE --" << endl;
    cout << " 1. Insert Zone into H1" << endl;
    cout << " 2. Search Zone in H1  (O(1) access)" << endl;
    cout << " 3. Update Zone in H1" << endl;
    cout << " 4. Delete Zone from H1" << endl;
    cout << " 5. Display H1 Full Table" << endl;
    cout << " -- H2: COLLISION HANDLING TABLE --" << endl;
    cout << " 6. Insert Zone into H2 (chaining)" << endl;
    cout << " 7. Search Zone in H2" << endl;
    cout << " 8. Delete Zone from H2" << endl;
    cout << " 9. Display H2 Chain Table" << endl;
    cout << " -- H3: FAST RETRIEVAL CACHE --" << endl;
    cout << "10. Add Zone to Cache (H3)" << endl;
    cout << "11. Search Zone in Cache (H3)" << endl;
    cout << "12. Invalidate Cache Entry" << endl;
    cout << "13. Display Cache (H3)" << endl;
    cout << " -- INTEGRATED OPERATIONS --" << endl;
    cout << "14. Fast Lookup (H3 Cache + H1 Table)" << endl;
    cout << "15. Load Sample Forest Data (all tables)" << endl;
    cout << "16. View Hash Function Demo" << endl;
    cout << " 0. Back to Main Menu" << endl;
    cout << "========================================" << endl;
    cout << "Enter choice: ";
}


// ----- Demo: Show how hash function works -----
void hashFunctionDemo() {
    cout << "\n--- Hash Function Demo ---" << endl;
    cout << "Formula: Index = ZoneID % TableSize (" << H1_SIZE << ")" << endl;
    cout << endl;
    cout << left << setw(10) << "ZoneID"
         << setw(12) << "TableSize"
         << setw(10) << "Index" << endl;
    cout << string(32, '-') << endl;

    int testKeys[] = {1, 3, 5, 7, 14, 16, 26, 39};
    for (int key : testKeys) {
        int idx = hashFunction(key, H1_SIZE);
        cout << left << setw(10) << key
             << setw(12) << H1_SIZE
             << setw(10) << idx;
        // Highlight collisions
        for (int k2 : testKeys)
            if (k2 != key && hashFunction(k2, H1_SIZE) == idx)
                cout << " <- COLLISION with Zone" << k2;
        cout << endl;
    }
    cout << "\nNote: Zone14 and Zone1 both map to index 1 -> collision!" << endl;
    cout << "      Zone16 and Zone3 both map to index 3 -> collision!" << endl;
    cout << "      H2 (chaining) handles these by linking at same slot." << endl;
}


// ----- Load sample data into all three tables -----
void loadSampleData(H1Table &H1, H2Table &H2, H3Cache &H3) {
    cout << "\n>>> Loading sample forest data into H1, H2, H3...\n" << endl;

    // Sample zones with realistic data
    ZoneRecord samples[] = {
        makeRecord(1,  25.0f, 5.0f,  60.0f, 0.0f),   // Zone 1  -> safe
        makeRecord(2,  27.0f, 8.0f,  58.0f, 0.0f),   // Zone 2  -> safe
        makeRecord(3,  62.0f, 82.0f, 15.0f, 0.9f),   // Zone 3  -> ON FIRE
        makeRecord(4,  48.0f, 55.0f, 30.0f, 0.5f),   // Zone 4  -> danger
        makeRecord(5,  29.0f, 12.0f, 55.0f, 0.0f),   // Zone 5  -> safe
        makeRecord(14, 38.0f, 35.0f, 40.0f, 0.2f),   // Zone 14 -> warning (collides with Zone1)
        makeRecord(16, 44.0f, 50.0f, 32.0f, 0.4f),   // Zone 16 -> danger  (collides with Zone3)
    };

    int n = 7;

    cout << "--- Inserting into H1 (Primary Table) ---" << endl;
    for (int i = 0; i < n; i++)
        insertH1(H1, samples[i]);

    cout << "\n--- Inserting into H2 (Collision Chaining) ---" << endl;
    for (int i = 0; i < n; i++)
        insertH2(H2, samples[i]);

    cout << "\n--- Adding hot zones to H3 Cache ---" << endl;
    // Only add the most-accessed/dangerous zones to cache
    addToCache(H3, samples[2]);  // Zone 3  (on fire - accessed most)
    addToCache(H3, samples[3]);  // Zone 4  (danger zone)
    addToCache(H3, samples[0]);  // Zone 1  (entry zone)

    cout << "\n[Sample data loaded successfully!]" << endl;
}

void runHashModule(int startChoice) {

    H1Table  H1;
    H2Table  H2;
    H3Cache  H3;

    // Auto-initialize all three structures
    cout << "\n>>> Initializing Hash Module...\n" << endl;
    initH1(H1);
    initH2(H2);
    initH3(H3);
    cout << "\n[ALL HASH STRUCTURES READY]\n" << endl;

    // Agar bahar se directly koi option call ho raha hai, sample data bhi load kar do taake retrieval/view kaam kare
    if (startChoice != 0) {
        loadSampleData(H1, H2, H3);
        cout << "[Sample data auto-loaded]\n";
    }

    int choice;

    do {
        if (startChoice != 0) {
            choice = startChoice;
            startChoice = 0;  
        } else {
            showHashMenu();
            cin >> choice;
        }

        switch (choice) {

            // ---- H1 Operations ----
            case 1: {
                int z; float t, s, h, f;
                cout << "Zone ID: ";           cin >> z;
                cout << "Temperature(C): ";    cin >> t;
                cout << "Smoke(0-100): ";      cin >> s;
                cout << "Humidity(%): ";       cin >> h;
                cout << "Fire level(0.0-1.0): "; cin >> f;
                insertH1(H1, makeRecord(z, t, s, h, f));
                break;
            }
            case 2: {
                int z;
                cout << "Zone ID to search: "; cin >> z;
                ZoneRecord result;
                searchH1(H1, z, result);
                break;
            }
            case 3: {
                int z; float t, s, h;
                cout << "Zone ID to update: "; cin >> z;
                cout << "New Temp(C): ";       cin >> t;
                cout << "New Smoke: ";         cin >> s;
                cout << "New Humidity: ";      cin >> h;
                updateH1(H1, z, t, s, h);
                invalidateCache(H3, z);  // clear stale cache entry
                break;
            }
            case 4: {
                int z;
                cout << "Zone ID to delete: "; cin >> z;
                deleteH1(H1, z);
                invalidateCache(H3, z);
                break;
            }
            case 5: displayH1(H1); break;

            // ---- H2 Operations ----
            case 6: {
                int z; float t, s, h, f;
                cout << "Zone ID: ";              cin >> z;
                cout << "Temperature(C): ";       cin >> t;
                cout << "Smoke(0-100): ";         cin >> s;
                cout << "Humidity(%): ";          cin >> h;
                cout << "Fire level(0.0-1.0): ";  cin >> f;
                insertH2(H2, makeRecord(z, t, s, h, f));
                break;
            }
            case 7: {
                int z;
                cout << "Zone ID to search: "; cin >> z;
                ZoneRecord result;
                searchH2(H2, z, result);
                break;
            }
            case 8: {
                int z;
                cout << "Zone ID to delete: "; cin >> z;
                deleteH2(H2, z);
                break;
            }
            case 9: displayH2(H2); break;

            // ---- H3 Cache Operations ----
            case 10: {
                int z; float t, s, h, f;
                cout << "Zone ID: ";              cin >> z;
                cout << "Temperature(C): ";       cin >> t;
                cout << "Smoke(0-100): ";         cin >> s;
                cout << "Humidity(%): ";          cin >> h;
                cout << "Fire level(0.0-1.0): ";  cin >> f;
                addToCache(H3, makeRecord(z, t, s, h, f));
                break;
            }
            case 11: {
                int z;
                cout << "Zone ID to search in cache: "; cin >> z;
                ZoneRecord result;
                searchH3(H3, z, result);
                break;
            }
            case 12: {
                int z;
                cout << "Zone ID to evict from cache: "; cin >> z;
                invalidateCache(H3, z);
                break;
            }
            case 13: displayH3(H3); break;

            // ---- Integrated Operations ----
            case 14: {
                int z;
                cout << "Zone ID for fast lookup: "; cin >> z;
                ZoneRecord result;
                fastLookup(H1, H3, z, result);
                break;
            }
            case 15:
                loadSampleData(H1, H2, H3);
                break;

            case 16:
                hashFunctionDemo();
                break;

            case 0:
                clearH2(H2);
                cout << "Returning to Main Menu..." << endl;
                break;

            default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 0);
}