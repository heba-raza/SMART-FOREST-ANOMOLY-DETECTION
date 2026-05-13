#include <iostream>
    #include <iomanip>   // for setw() etc
    #include <cmath>     
    #include <cstring>  
    using namespace std;


    // Grid size 2D forest zone matrix ky liye
    const int ROWS = 5;
    const int COLS = 5;

    const int MAX_READINGS = 50;//ye limit hai for dynamic sensor array 

    const float TEMP_FIRE_THRESHOLD     = 45.0;  // temp > 45 hua to fire risk
    const float SMOKE_FIRE_THRESHOLD    = 70.0;  // smoke > 70 hua to fire risk
    const float HUMIDITY_DRY_THRESHOLD  = 20.0;  // humidity < 20 hua to dry
    const float NOISE_DELTA             = 10.0;  // sudden spike = noise
    const float ANOMALY_THETA           = 15.0;  // deviation from normal = anomaly

    const float BOUNDARY_DIFF          = 10.0;  // difference between zones

    
    //A1 Static Baseline Array (1D)(it stores normal conditions for each zone jo use hoty for comparison)
    // Time Complexity: O(1) for access
    struct StaticBaseline {
        float temperature[ROWS * COLS]; // normal temp per zone
        float smoke[ROWS * COLS];
        float humidity[ROWS * COLS];
        int   zoneCount;              
    };

    // Time Complexity: O(n)
    void initStaticBaseline(StaticBaseline &A1) {
        A1.zoneCount = ROWS * COLS;
//A1 with normal baseline values 
        for (int i = 0; i < A1.zoneCount; i++) {
                A1.temperature[i] = 25.0; 
                A1.smoke[i]       = 0.0;  
                A1.humidity[i]    = 60.0; 
            }

    cout << "[A1] Static Baseline Array initialized." << endl;
    cout << "     Normal Temp=25C | Smoke=0 | Humidity=60%" << endl;
    }

    void displayBaseline(const StaticBaseline &A1) {
        cout << "\n--- A1: Static Baseline Array ---" << endl;
        cout << left << setw(8) << "Zone"
            << setw(12) << "Temp(C)"
            << setw(12) << "Smoke"
            << setw(12) << "Humidity(%)" << endl;
        cout << string(44, '-') << endl;

        for (int i = 0; i < A1.zoneCount; i++) {
            cout << left << setw(8) << i+1
                << setw(12) << A1.temperature[i]
                << setw(12) << A1.smoke[i]
                << setw(12) << A1.humidity[i] << endl;
        }
    }


   //A2 Dynamic Sensor Array (1D)
   // (it stores live sensor readings from the forest zones)
    // Time Complexity: O(1) for insert at end + O(n) for search
    struct DynamicSensorArray {
        float temperature[MAX_READINGS]; 
        float smoke[MAX_READINGS];       
        float humidity[MAX_READINGS];    
        int   zoneID[MAX_READINGS];     
        int   count;                     
    };

        void initDynamicSensor(DynamicSensorArray &A2) {
            A2.count = 0;
            cout << "[A2] Dynamic Sensor Array initialized (empty)." << endl;
        }

    // Add new sensor reading in A2
    // Time Complexity: O(1)
    bool addSensorReading(DynamicSensorArray &A2, int zone,float temp, float smoke, float humidity) {
        if (A2.count >= MAX_READINGS) {
            cout << "[A2] ERROR: Sensor array is full! Cannot add more." << endl;
            return false;
        }

        int idx = A2.count;
        A2.zoneID[idx]      = zone;
        A2.temperature[idx] = temp;
        A2.smoke[idx]       = smoke;
        A2.humidity[idx]    = humidity;
        A2.count++;

        cout << "[A2] Reading #" << A2.count << " stored -> "
                << "Zone:" << zone
                << " Temp:" << temp << "C"
                << " Smoke:" << smoke
                << " Humidity:" << humidity << "%" << endl;
        return true;
    }

    // Display all stored sensor readings in A2
    void displaySensorReadings(const DynamicSensorArray &A2) {
        if (A2.count == 0) {
            cout << "[A2] No sensor readings stored yet." << endl;
            return;
        }
        cout << "\n--- A2: Dynamic Sensor Stream Array ---" << endl;
        cout << left << setw(8)  << "Reading"
            << setw(8)  << "Zone"
            << setw(12) << "Temp(C)"
            << setw(12) << "Smoke"
            << setw(14) << "Humidity(%)" << endl;
        cout << string(54, '-') << endl;

        for (int i = 0; i < A2.count; i++) {
                cout << left << setw(8)  << i+1
                    << setw(8)  << A2.zoneID[i]
                    << setw(12) << A2.temperature[i]
                    << setw(12) << A2.smoke[i]
                    << setw(14) << A2.humidity[i] << endl;
        }
    }


 //A3 Static Forest Grid Matrix (2D)
//(ye represents the forest as a grid of zones with fixed baseline values)
    // Time Complexity: O(1) access for access and O(n*m) full scan
    struct StaticGridMatrix {
        float temperature[ROWS][COLS];  // baseline temp grid
        float smoke[ROWS][COLS];       
        float humidity[ROWS][COLS];     
    };

    // Initialize A3 static grid with predefined values
    void initStaticGrid(StaticGridMatrix &A3) {
        // Pre-defined forest zone baseline values
            float tempInit[ROWS][COLS] = {
                {25, 26, 24, 25, 27},
                {26, 25, 25, 26, 24},
                {24, 25, 26, 25, 25},
                {25, 27, 25, 24, 26},
                {26, 25, 27, 25, 24}
        };
        float smokeInit[ROWS][COLS] = {
                {0, 0, 0, 0, 0},
                {0, 0, 0, 0, 0},
                {0, 0, 0, 0, 0},
                {0, 0, 0, 0, 0},
                {0, 0, 0, 0, 0}
        };
        float humidInit[ROWS][COLS] = {
                {60, 62, 58, 61, 63},
                {59, 60, 61, 62, 60},
                {61, 60, 59, 63, 61},
                {62, 61, 60, 59, 60},
                {60, 63, 61, 60, 62}
        };

        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++) {
                A3.temperature[r][c] = tempInit[r][c];
                A3.smoke[r][c]       = smokeInit[r][c];
                A3.humidity[r][c]    = humidInit[r][c];
            }
        cout << "[A3] Static Forest Grid Matrix initialized." << endl;
    }

    // Display the 2D static grid 
    void displayStaticGrid(const StaticGridMatrix &A3, int param) {
        string label;
        if (param == 0)      label = "Temperature (C)";
        else if (param == 1) label = "Smoke Level";
        else                 label = "Humidity (%)";

        cout << "\n--- A3: Static Forest Grid - " << label << " ---" << endl;
        cout << "     ";
        for (int c = 0; c < COLS; c++)
            cout << "  C" << c+1 << "  ";
        cout << endl;
        cout << "     " << string(COLS * 6, '-') << endl;

        for (int r = 0; r < ROWS; r++) {
            cout << "R" << r+1 << " | ";
            for (int c = 0; c < COLS; c++) {
                float val;
                if (param == 0)      val = A3.temperature[r][c];
                else if (param == 1) val = A3.smoke[r][c];
                else                 val = A3.humidity[r][c];
                cout << setw(5) << fixed << setprecision(1) << val << " ";
            }
            cout << endl;
        }
    }

//A4 Dynamic Terrain Matrix (2D)
//(ye represents the live state of the forest zones, updated with new sensor data)
    // Time Complexity: O(1) per update, O(n*m) for full scan
    struct DynamicTerrainMatrix {
        float temperature[ROWS][COLS]; // live temp grid
        float smoke[ROWS][COLS];       // live smoke grid
        float humidity[ROWS][COLS];    // live humidity grid
        bool  updated[ROWS][COLS];     // tracks which cells updated
    };

    // Initialize A4 by copying from static baseline A3
    void initDynamicTerrain(DynamicTerrainMatrix &A4, const StaticGridMatrix &A3) {
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++) {
                A4.temperature[r][c] = A3.temperature[r][c];
                A4.smoke[r][c]       = A3.smoke[r][c];
                A4.humidity[r][c]    = A3.humidity[r][c];
                A4.updated[r][c]     = false;
            }
        cout << "[A4] Dynamic Terrain Matrix initialized from A3 baseline." << endl;
    }

    // Update a specific cell in A4 with new sensor data and Time Complexity: O(1)
    void updateTerrainCell(DynamicTerrainMatrix &A4, int row, int col,float temp, float smoke, float humidity) {
        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
            cout << "[A4] ERROR: Invalid cell position (" << row << "," << col << ")" << endl;
            return;
        }
                A4.temperature[row][col] = temp;
                A4.smoke[row][col]       = smoke;
                A4.humidity[row][col]    = humidity;
                A4.updated[row][col]     = true;

        cout << "[A4] Cell (" << row+1 << "," << col+1 << ") updated -> "<< "Temp:" << temp
         << "C Smoke:" << smoke<< " Humidity:" << humidity << "%" << endl;
    }

    void displayDynamicGrid(const DynamicTerrainMatrix &A4, int param) {
        string label;
        if (param == 0)      label = "Temperature (C)";
        else if (param == 1) label = "Smoke Level";
        else                 label = "Humidity (%)";

        cout << "\n--- A4: Dynamic Terrain Matrix - " << label << " ---" << endl;
        cout << "     ";
        for (int c = 0; c < COLS; c++)
            cout << "  C" << c+1 << "  ";
        cout << endl;
        cout << "     " << string(COLS * 6, '-') << endl;

        for (int r = 0; r < ROWS; r++) {
            cout << "R" << r+1 << " | ";
            for (int c = 0; c < COLS; c++) {
                float val;
                if (param == 0)      val = A4.temperature[r][c];
                else if (param == 1) val = A4.smoke[r][c];
                else                 val = A4.humidity[r][c];

                // Mark updated cells with *
                string marker = A4.updated[r][c] ? "*" : " ";
                cout << setw(4) << fixed << setprecision(1) << val << marker << " ";
            }
            cout << endl;
        }
        cout << "(* = recently updated cell)" << endl;
    }


   // Operation 1 that Compare A2 live readings with A1 baseline 
    // Time Complexity: O(n)
    void compareWithBaseline(const DynamicSensorArray &A2,
                            const StaticBaseline &A1) {
        cout << "\n--- Comparing A2 Live Readings vs A1 Baseline ---" << endl;

        if (A2.count == 0) {
            cout << "No sensor readings to compare." << endl;
            return;
        }

        bool foundDeviation = false;

    for (int i = 0; i < A2.count; i++) {
            int z = A2.zoneID[i] - 1;  // zone index (0-based)
            if (z < 0 || z >= A1.zoneCount) continue;

            float tempDiff  = fabs(A2.temperature[i] - A1.temperature[z]);
            float smokeDiff = fabs(A2.smoke[i]       - A1.smoke[z]);
            float humidDiff = fabs(A2.humidity[i]    - A1.humidity[z]);

            cout << "Reading #" << i+1 << " Zone " << A2.zoneID[i] << ": ";

            bool ok = true;

            if (tempDiff > ANOMALY_THETA) {
                cout << "TEMP DEVIATION(+" << tempDiff << "C) ";
                ok = false;
                foundDeviation = true;
            }
            if (smokeDiff > ANOMALY_THETA) {
                cout << "SMOKE DEVIATION(+" << smokeDiff << ") ";
                ok = false;
                foundDeviation = true;
            }
            if (humidDiff > ANOMALY_THETA) {
                cout << "HUMIDITY DEVIATION(+" << humidDiff << "%) ";
                ok = false;
                foundDeviation = true;
            }

            if (ok)
                cout << "NORMAL";
            cout << endl;
        }

        if (!foundDeviation)
            cout << "All readings are within normal range." << endl;
    }


    // Operation 2: Boundary Detection in A4 (detect zones with sharp changes)
    // Time Complexity: O(n*m) where n=rows, m=cols
    // ============================================================
    void detectAnomalies(const DynamicTerrainMatrix &A4) {
        cout << "\n--- Anomaly Detection on A4 Dynamic Grid ---" << endl;

        bool found = false;

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                float t = A4.temperature[r][c];
                float s = A4.smoke[r][c];
                float h = A4.humidity[r][c];

                bool anomaly = false;
                string reason = "";

                if (t > TEMP_FIRE_THRESHOLD) {
                    reason += "FIRE_RISK(Temp=" + to_string((int)t) + "C) ";
                    anomaly = true;
                }
                if (s > SMOKE_FIRE_THRESHOLD) {
                    reason += "SMOKE_ALERT(Smoke=" + to_string((int)s) + ") ";
                    anomaly = true;
                }
                if (h < HUMIDITY_DRY_THRESHOLD) {
                    reason += "DRY_CONDITION(Humidity=" + to_string((int)h) + "%) ";
                    anomaly = true;
                }

                if (anomaly) {
                    cout << "  [!] ANOMALY at Cell("
                        << r+1 << "," << c+1 << "): " << reason << endl;
                    found = true;
                }
            }
        }

        if (!found)
            cout << "  No anomalies detected. Forest conditions are normal." << endl;
    }


    // Operation 3 Spatial Interpolation for missing data in A4
    // If a cell has missing data estimate it using neighbors.
    // Time Complexity: O(1) per cell
    void spatialInterpolation(DynamicTerrainMatrix &A4, int row, int col) {
        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
            cout << "[Interpolation] ERROR: Invalid cell." << endl;
            return;
        }

        cout << "\n--- Spatial Interpolation for Cell("
            << row+1 << "," << col+1 << ") ---" << endl;
        cout << "Cell value is missing. Estimating using neighbors..." << endl;

        //neighbor values
        float sumTemp = 0, sumSmoke = 0, sumHumid = 0;
        int   count   = 0;

        //Top neighbor
        if (row - 1 >= 0) {
            sumTemp  += A4.temperature[row-1][col];
            sumSmoke += A4.smoke[row-1][col];
            sumHumid += A4.humidity[row-1][col];
            count++;
            cout << "  Top    (" << row << "," << col+1 << "): "
                << "T=" << A4.temperature[row-1][col] << endl;
        }
        //Bottom neighbor
        if (row + 1 < ROWS) {
            sumTemp  += A4.temperature[row+1][col];
            sumSmoke += A4.smoke[row+1][col];
            sumHumid += A4.humidity[row+1][col];
            count++;
            cout << "  Bottom (" << row+2 << "," << col+1 << "): "
                << "T=" << A4.temperature[row+1][col] << endl;
        }
        //Left neighbor
        if (col - 1 >= 0) {
            sumTemp  += A4.temperature[row][col-1];
            sumSmoke += A4.smoke[row][col-1];
            sumHumid += A4.humidity[row][col-1];
            count++;
            cout << "  Left   (" << row+1 << "," << col << "): "
                << "T=" << A4.temperature[row][col-1] << endl;
        }
        //Right neighbor
        if (col + 1 < COLS) {
            sumTemp  += A4.temperature[row][col+1];
            sumSmoke += A4.smoke[row][col+1];
            sumHumid += A4.humidity[row][col+1];
            count++;
            cout << "  Right  (" << row+1 << "," << col+2 << "): "
                << "T=" << A4.temperature[row][col+1] << endl;
        }

        if (count == 0) {
            cout << "  Cannot interpolate - no valid neighbors." << endl;
            return;
        }
                float estTemp  = sumTemp  / count;
                float estSmoke = sumSmoke / count;
                float estHumid = sumHumid / count;

        // Fill in estimated values
        A4.temperature[row][col] = estTemp;
        A4.smoke[row][col]       = estSmoke;
        A4.humidity[row][col]    = estHumid;
        A4.updated[row][col]     = true;

        cout << "\n  Estimated Values for Cell(" << row+1 << "," << col+1 << "):" << endl;
        cout << "  Temperature = " << fixed << setprecision(2) << estTemp  << " C" << endl;
        cout << "  Smoke Level = " << fixed << setprecision(2) << estSmoke      << endl;
        cout << "  Humidity    = " << fixed << setprecision(2) << estHumid << " %" << endl;
        cout << "  [Interpolation complete]" << endl;
    }


   // Operation 4: Boundary Detection in A4 (detect zones with sharp changes)
   // If adjacent cells differ by more than doundary difference mark as boundary.
    // Time Complexity: O(n*m)
    void detectBoundaries(const DynamicTerrainMatrix &A4) {
        cout << "\n--- Boundary Detection on A4 Temperature Grid ---" << endl;
        cout << "Threshold for boundary = " << BOUNDARY_DIFF << " C difference" << endl;

        bool found = false;

        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                float current = A4.temperature[r][c];

    // Check right neighbor
        if (c + 1 < COLS) {
        float right = A4.temperature[r][c+1];
            if (fabs(current - right) >= BOUNDARY_DIFF) {
                cout << "  [BOUNDARY] Between ("
                << r+1 << "," << c+1 << ")="  << current<< "C  and  ("<< r+1 << "," 
                << c+2 << ")=" << right<< "C  | Diff=" << fabs(current - right) << "C" << endl;
                        found = true;
                    }
                }
    // Check bottom neighbor
        if (r + 1 < ROWS) {
        float below = A4.temperature[r+1][c];
            if (fabs(current - below) >= BOUNDARY_DIFF) {
                cout << "  [BOUNDARY] Between ("<< r+1 << "," << c+1 << ")=" << current
                << "C  and  ("<< r+2 << "," << c+1 << ")=" << below<< "C  | Diff=" << fabs(current - below) << "C" << endl;
                        found = true;
                    }}
            }
        }
        if (!found)
            cout << "  No sharp boundaries detected. Forest conditions are uniform." << endl;
    }


    //Operation 5 to Noise Filtering in A2 Sensor Stream
    //(detect sudden spikes in readings that exceed noise delta threshold)
    // Time Complexity: O(n)
    void filterNoise(DynamicSensorArray &A2) {
        cout << "\n--- Noise Filtering on A2 Sensor Stream ---" << endl;
        cout << "Noise delta threshold = " << NOISE_DELTA << endl;

        if (A2.count < 2) {
            cout << "Not enough readings to detect noise." << endl;
            return;
        }

        int noiseCount = 0;

        for (int i = 1; i < A2.count; i++) {
            float tempDiff  = fabs(A2.temperature[i] - A2.temperature[i-1]);
            float smokeDiff = fabs(A2.smoke[i]       - A2.smoke[i-1]);
            float humidDiff = fabs(A2.humidity[i]    - A2.humidity[i-1]);

            bool isNoise = false;
            string noiseType = "";

                if (tempDiff >= NOISE_DELTA) {
                    noiseType += "TEMP_SPIKE(diff=" + to_string((int)tempDiff) + ") ";
                    isNoise = true;
                }
                if (smokeDiff >= NOISE_DELTA) {
                    noiseType += "SMOKE_SPIKE(diff=" + to_string((int)smokeDiff) + ") ";
                    isNoise = true;
                }
                if (humidDiff >= NOISE_DELTA) {
                    noiseType += "HUMIDITY_SPIKE(diff=" + to_string((int)humidDiff) + ") ";
                    isNoise = true;
                }

            if (isNoise) {
                cout << "  [NOISE] Reading #" << i+1
                    << " Zone " << A2.zoneID[i]
                    << " -> " << noiseType << endl;
                noiseCount++;
            } else {
                cout << "  [OK]    Reading #" << i+1
                    << " Zone " << A2.zoneID[i] << " -> Normal" << endl;
            }
        }

        cout << "\n  Total noise readings detected: " << noiseCount << endl;
    }


// Emergency Monitoring Loop
    void showArrayMenu() {
        cout << "\n========================================" << endl;
        cout << "   ARRAY MODULE MENU" << endl;
        cout << "========================================" << endl;
        cout << " 1. Initialize All Arrays" << endl;
        cout << " 2. Add Sensor Reading (A2)" << endl;
        cout << " 3. Update Forest Grid Cell (A4)" << endl;
        cout << " 4. Display Baseline Array (A1)" << endl;
        cout << " 5. Display Sensor Readings (A2)" << endl;
        cout << " 6. Display Static Grid A3" << endl;
        cout << " 7. Display Dynamic Grid A4" << endl;
        cout << " 8. Compare Readings with Baseline" << endl;
        cout << " 9. Detect Anomalies (Threshold Check)" << endl;
        cout << "10. Spatial Interpolation (Fix Missing Cell)" << endl;
        cout << "11. Detect Boundaries" << endl;
        cout << "12. Filter Noise from Sensor Data" << endl;
        cout << " 0. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Enter choice: ";
    }


   // Main function to run the array module with menu-driven interface
    // startChoice is ky agar 0 se alag ho, toh seedha woh option chalega
    void runArrayModule(int startChoice) {

        // Create all 4 array structures
            StaticBaseline      A1;
            DynamicSensorArray  A2;
            StaticGridMatrix    A3;
            DynamicTerrainMatrix A4;

        bool initialized = false;
        if (startChoice != 0) {
            initStaticBaseline(A1);
            initDynamicSensor(A2);
            initStaticGrid(A3);
            initDynamicTerrain(A4, A3);
            initialized = true;
            cout << "\n[Arrays auto-initialized]\n";
        }

        int choice;
        do {
            // Agar startChoice diya gaya hai toh seedha woh use karo warna normal menu dikhaao
            if (startChoice != 0) {
                choice = startChoice;
                startChoice = 0;  // sirf ek baar use hoga, phir normal menu
            } else {
                showArrayMenu();
                cin >> choice;
            }

            switch (choice) {
                case 1: {
                        cout << "\n>>> Initializing All Array Structures...\n" << endl;
                        initStaticBaseline(A1);
                        initDynamicSensor(A2);
                        initStaticGrid(A3);
                        initDynamicTerrain(A4, A3);
                        initialized = true;
                        cout << "\n[SUCCESS] All arrays initialized!" << endl;
                    break;
                }
                case 2: {
                    if (!initialized) { cout << "Please initialize first (option 1).\n"; break; }
                    int zone;
                    float temp, smoke, hum;
                    cout << "Enter Zone (1-" << ROWS*COLS << "): "; cin >> zone;
                    cout << "Enter Temperature (C): ";    cin >> temp;
                    cout << "Enter Smoke Level (0-100): "; cin >> smoke;
                    cout << "Enter Humidity (%): ";        cin >> hum;
                    addSensorReading(A2, zone, temp, smoke, hum);
                    break;
                }

                //Update Grid Cell 
                case 3: {
                    if (!initialized) { cout << "Please initialize first (option 1).\n"; break; }
                    int r, c;
                    float temp, smoke, hum;
                    cout << "Enter Row (1-" << ROWS << "): "; cin >> r;
                    cout << "Enter Col (1-" << COLS << "): "; cin >> c;
                    cout << "Enter Temperature: "; cin >> temp;
                    cout << "Enter Smoke: ";       cin >> smoke;
                    cout << "Enter Humidity: ";    cin >> hum;
                    updateTerrainCell(A4, r-1, c-1, temp, smoke, hum);
                    break;
                }
                case 4: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    displayBaseline(A1);
                    break;
                }

                case 5: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    displaySensorReadings(A2);
                    break;
                }

                case 6: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    int p;
                    cout << "Display: 0=Temperature, 1=Smoke, 2=Humidity: ";
                    cin >> p;
                    displayStaticGrid(A3, p);
                    break;
                }
                case 7: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    int p;
                    cout << "Display: 0=Temperature, 1=Smoke, 2=Humidity: ";
                    cin >> p;
                    displayDynamicGrid(A4, p);
                    break;
                }
                case 8: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    compareWithBaseline(A2, A1);
                    break;
                }
                case 9: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    detectAnomalies(A4);
                    break;
                }
                case 10: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    int r, c;
                    cout << "Enter Row of FAILED sensor (1-" << ROWS << "): "; cin >> r;
                    cout << "Enter Col of FAILED sensor (1-" << COLS << "): "; cin >> c;
                    spatialInterpolation(A4, r-1, c-1);
                    break;
                }
                case 11: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    detectBoundaries(A4);
                    break;
                }
                case 12: {
                    if (!initialized) { cout << "Please initialize first.\n"; break; }
                    filterNoise(A2);
                    break;
                }

                case 0:
                    cout << "Returning to Main Menu..." << endl;
                    break;

                default:
                    cout << "Invalid choice. Please try again." << endl;
            }

        } while (choice != 0);
    }