#include <windows.h>
#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
#include<vector>
#include<ctime>        // for auto date stamp
#include<cstdio>       // Added for remove() and rename()

using namespace std;

const string DB_FILE   = "hotel_database.csv";   // CSV filename
const string CSV_HEADER = "RoomID,GuestName,CheckIn,CheckOut,RoomType,Status";

vector<string> splitCSV(const string& line) 
{
    vector<string> fields;
    stringstream ss(line);
    string field;
    while (getline(ss, field, ',')) 
    {
        fields.push_back(field);
    }
    return fields;
}

// C++98 compliant alternative to std::to_string
string intToString(int value) {
    stringstream ss;
    ss << value;
    return ss.str();
}

string getToday() 
{
    time_t now = time(0);
    tm* ltm = localtime(&now);
    string y = intToString(1900 + ltm->tm_year);
    string m = (ltm->tm_mon + 1 < 10 ? "0" : "") + intToString(ltm->tm_mon + 1);
    string d = (ltm->tm_mday    < 10 ? "0" : "") + intToString(ltm->tm_mday);
    return y + "-" + m + "-" + d;
}

//FUNCTION 1 (initializeDatabase)
void initializeDatabase() {
    // Try to open file for READING first - Using .c_str() for backwards compatibility
    ifstream checkFile(DB_FILE.c_str());
    if (checkFile.good()) 
    {
        // File already exists – nothing to do
        cout << "[DB] Database file found: " << DB_FILE << endl;
        checkFile.close();
    }
    else 
    {
        // create File
        checkFile.close();
        ofstream newFile(DB_FILE.c_str());
        if (newFile.is_open()) 
        {
            newFile << CSV_HEADER << endl;   // Write column headers
            newFile.close();
            cout << "[DB] New database created: " << DB_FILE << endl;
        } 
        else 
        {
            cerr << "[ERROR] Could not create database file!" << endl;
        }
    }
}

//FUNCTION 2 (For unique room ID)
bool isUnique(const string& roomID) 
{
    ifstream file(DB_FILE.c_str());
    string line;
    getline(file, line);
    // Check each data row
    while (getline(file, line)) 
    {
        if (line.empty()) continue;
        vector<string> fields = splitCSV(line);
        if (!fields.empty() && fields[0] == roomID) 
        {
            file.close();
            return false;   // Found a duplicate
        }
    }
    file.close();
    return true;    // No duplicate found
}

void appendRecord(const string& data) 
{
    // Open file in APPEND mode
    ofstream file(DB_FILE.c_str(), ios::app);
    if (file.is_open()) 
    {
        file << data << endl;    // Add the new record
        file.close();
        cout << "[DB] Record saved successfully." << endl;
    } 
    else 
    {
        cerr << "[ERROR] Could not open file for writing!" << endl;
    }
}

void searchByID(const string& roomID) 
{
    ifstream file(DB_FILE.c_str());
    string line;
    bool found = false;
    cout << "\n--- Search Result ---" << endl;
    // Skip header
    getline(file, line);
    // Sequential search through all rows
    while (getline(file, line)) 
    {
        if (line.empty()) continue;
        vector<string> f = splitCSV(line);
        
        // Match exact RoomID instead of partial prefix
        if (!f.empty() && f[0] == roomID) 
        {
            //print the record
            cout << "  Room ID   : " << (f.size() > 0 ? f[0] : "N/A") << endl;
            cout << "  Guest     : " << (f.size() > 1 ? f[1] : "N/A") << endl;
            cout << "  Check-In  : " << (f.size() > 2 ? f[2] : "N/A") << endl;
            cout << "  Check-Out : " << (f.size() > 3 ? f[3] : "N/A") << endl;
            cout << "  Room Type : " << (f.size() > 4 ? f[4] : "N/A") << endl;
            cout << "  Status    : " << (f.size() > 5 ? f[5] : "N/A") << endl;
            found = true;
            break;   // Stop once found
        }
    }
    if (!found) 
    {
        cout << "  No record found for Room ID: " << roomID << endl;
    }
    cout << "---------------------\n" << endl;
    file.close();
}

void updateRecord(const string& roomID, const string& newData) {
    ifstream inFile(DB_FILE.c_str());
    ofstream tempFile("temp_hotel.csv");   // Temporary working file
    string line;
    bool updated = false;

    // Keep the header intact
    if (getline(inFile, line)) {
        tempFile << line << endl;
    }

    while (getline(inFile, line)) 
    {
        if (line.empty()) {
            tempFile << line << endl;
            continue;
        }

        vector<string> f = splitCSV(line);
        if (!f.empty() && f[0] == roomID) 
        {
            // This is the row to change
            if (!newData.empty()) {
                tempFile << newData << endl;   // UPDATE: write new data
                updated = true;
                cout << "[DB] Record updated." << endl;
            } else {
                // DELETE: simply don't write this line
                updated = true;
                cout << "[DB] Record deleted." << endl;
            }
        } else {
            // All other rows go through unchanged
            tempFile << line << endl;
        }
    }
    inFile.close();
    tempFile.close();

    if (!updated) 
    {
        cout << "[DB] Room ID not found. Nothing changed." << endl;
        remove("temp_hotel.csv"); // Clean up temp file if nothing changed
    } else {
        // Replace original file with the temp file
        remove(DB_FILE.c_str());                     // Delete original
        rename("temp_hotel.csv", DB_FILE.c_str());   // Rename temp -> original
    }
}

//EXTRA: displayAllRecords()
void displayAllRecords() {
    ifstream file(DB_FILE.c_str());
    string line;
    int count = 0;
    cout << "\n========== ALL HOTEL RECORDS ==========" << endl;
    cout << "RoomID | Guest           | Check-In   | Check-Out  | Type    | Status" << endl;
    cout << "-----------------------------------------------------------------------" << endl;
    // Skip header
    getline(file, line);
    while (getline(file, line)) {
        if (line.empty()) continue;    // Skip blank lines
        vector<string> f = splitCSV(line);
        // Print each field with fixed width for alignment
        printf("%-7s| %-16s| %-11s| %-11s| %-8s| %s\n",
            (f.size()>0 ? f[0].c_str() : ""),
            (f.size()>1 ? f[1].c_str() : ""),
            (f.size()>2 ? f[2].c_str() : ""),
            (f.size()>3 ? f[3].c_str() : ""),
            (f.size()>4 ? f[4].c_str() : ""),
            (f.size()>5 ? f[5].c_str() : "")
        );
        count++;
    }
    cout << "-----------------------------------------------------------------------" << endl;
    cout << "Total records: " << count << endl;
    cout << "========================================\n" << endl;
    file.close();
}

void showMenu() 
{
    cout<<"+--------------------------------------+" << endl;
    cout<<"|     HOTEL MANAGEMENT SYSTEM          |" << endl; 
    cout<<"|     ESP32 + PC Hybrid Database       |" << endl;
    cout<<"|--------------------------------------|" << endl;
    cout<<"|  1. Book a Room   (uses ESP32 key)   |" << endl;
    cout<<"|  2. Search a Room by ID              |" << endl;
    cout<<"|  3. Update Guest Info                |" << endl;
    cout<<"|  4. Delete a Record                  |" << endl;
    cout<<"|  5. View All Records                 |" << endl;
    cout<<"|  0. Exit                             |" << endl;
    cout<<"+--------------------------------------+" << endl;
    cout<<"Enter choice: ";
}

// For ESP32 communication
string getKeyFromESP32() 
{
    string key;
    cout << "\n[ESP32] On your Arduino Serial Monitor, send GET_KEY." << endl;
    cout << "[ESP32] Type the Room ID the ESP32 replied with: ";
    cin >> key;
    return key;
}

int main() {
	// 1. Open the Serial Port (Adjust "COM10" to your ESP32 port    chage the \\\\.\\\\\\COM10  to just  COMX where X is your serial port)
    HANDLE hSerial = CreateFile("\\\\.\\COM10", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hSerial == INVALID_HANDLE_VALUE) {
        std::cerr << "Error opening serial port!" << std::endl;
        return 1;
    }

    // 2. Set Serial Parameters
    DCB dcbSerialParams = { 0 };
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    GetCommState(hSerial, &dcbSerialParams);
    dcbSerialParams.BaudRate = CBR_115200;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    SetCommState(hSerial, &dcbSerialParams);

    // 3. Send 'R' to the ESP32 to request the string  
    DWORD bytesWritten;
    char request = 'R';
    WriteFile(hSerial, &request, 1, &bytesWritten, NULL);

    // 4. Read the response string
    char szBuff[11] = { 0 }; // Buffer for 10 bytes + null terminator
    DWORD bytesRead;
   
    std::cout << "Waiting for ESP32 response..." << std::endl; //you'll press the rts button in the esp then it will work
   
    // Simple loop to wait for data
    if (ReadFile(hSerial, szBuff, 10, &bytesRead, NULL)) {
        std::cout << "Received Key: " << szBuff << std::endl;
    }

    CloseHandle(hSerial);
    initializeDatabase();
    int choice = -1;
    
    while (choice != 0) {
        showMenu();
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n'); // Fixed multi-character warning
            continue;
        }
        cin.ignore(); // clear newline character left behind by cin >>

        if (choice == 1) {
            string roomID = getKeyFromESP32();
            if (!isUnique(roomID)) {
                cout << "[ERROR] This room ID is already booked!\n\n";
                continue;
            }
            string name, type, status;
            cout << "Enter Guest Name: ";
            getline(cin, name);
            cout << "\nEnter Room Type: ";
            getline(cin, type);
            cout << "\nEnter People: ";
            getline(cin, status);
            
            string record = roomID + "," + name + "," + getToday() + ",Pending," + type + "," + status;
            appendRecord(record);
        }
        else if (choice == 2) {
            string id;
            cout << "Enter Room ID to search: ";
            cin >> id;
            searchByID(id);
        }
        else if (choice == 3) {
            string id, name, type, status, in, out;
            cout << "Enter Room ID to update: ";
            cin >> id;
            cin.ignore();
            cout << "\n Enter New Guest Name: ";
            getline(cin, name);
            cout << "\n Enter Check-In Date (or press enter for today): ";
            getline(cin, in); if(in.empty()) in = getToday();
            cout << "\n Enter Check-Out Date: ";
            getline(cin, out);
            cout << "\n Enter Room Type: ";
            getline(cin, type);
            cout << "\n Enter Status: ";
            getline(cin, status);
            
            string newData = id + "," + name + "," + in + "," + out + "," + type + "," + status;
            updateRecord(id, newData);
        }
        else if (choice == 4) {
            string id;
            cout << "Enter Room ID to delete: ";
            cin >> id;
            updateRecord(id, ""); // Passing empty string triggers deletion
        }
        else if (choice == 5) {
            displayAllRecords();
        }
    }
    cout << "Thank You!" << endl;
    return 0;
}
