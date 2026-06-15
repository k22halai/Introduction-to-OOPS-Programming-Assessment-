#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// ==========================================
// 1. OOP Structure: Encapsulating Data & Logic
// ==========================================
class ProductivityTracker {
private:
    const string FILE_NAME = "productivity_data.txt";
    const int DAYS_IN_WEEK = 7;
    const string DAYS[7] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

    // Helper method to clear input stream errors (Prevents infinite runtime loops)
    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    // Core Feature 1: Log daily study hours and save directly to file
    void logHours() {
        ofstream outFile(FILE_NAME, ios::trunc); // Overwrites previous week's logs
        
        if (!outFile) {
            cout << "\n[Error] Could not open file for writing! Check disk permissions.\n";
            return;
        }

        cout << "\n=========================================\n";
        cout << "        LOG DAILY STUDY HOURS            \n";
        cout << "=========================================\n";
        cout << "Enter the hours studied for each day (0.0 to 24.0):\n\n";

        float hours;
        for (int i = 0; i < DAYS_IN_WEEK; i++) {
            while (true) {
                cout << DAYS[i] << ": ";
                if (cin >> hours) {
                    if (hours >= 0.0f && hours <= 24.0f) {
                        outFile << DAYS[i] << " " << hours << "\n";
                        break; // Valid input, move to next day
                    } else {
                        cout << "  [Invalid] Hours must be between 0.0 and 24.0.\n";
                    }
                } else {
                    cout << "  [Error] Please enter a valid numerical decimal value.\n";
                    clearInputBuffer();
                }
            }
        }
        
        outFile.close();
        cout << "\n[Success] Weekly study logs successfully secured in '" << FILE_NAME << "'.\n";
    }

    // Core Feature 2: Read data from file and process analytical report
    void generateReport() {
        ifstream inFile(FILE_NAME);
        
        if (!inFile) {
            cout << "\n[Notice] No productivity logs found. Please log your hours first (Option 1).\n";
            return;
        }

        cout << "\n=========================================\n";
        cout << "         WEEKLY PRODUCTIVITY REPORT       \n";
        cout << "=========================================\n";
        cout << left << setw(15) << "Day" << "Hours Studied\n";
        cout << "-----------------------------------------\n";

        string day;
        float hours;
        float totalHours = 0.0f;
        int daysLogged = 0;
        
        float maxHours = -1.0f;
        string mostProductiveDay = "None";

        // Reading line-by-line using structured file stream extraction
        while (inFile >> day >> hours) {
            cout << left << setw(15) << day << fixed << setprecision(1) << hours << " hrs\n";
            totalHours += hours;
            daysLogged++;

            if (hours > maxHours) {
                maxHours = hours;
                mostProductiveDay = day;
            }
        }
        inFile.close();

        if (daysLogged == 0) {
            cout << "[Warning] Data file exists but appears to be empty.\n";
            return;
        }

        // Preventing Integer Division/Truncation error by using floats
        float averageHours = totalHours / static_cast<float>(daysLogged);

        cout << "-----------------------------------------\n";
        cout << left << setw(20) << "Total Study Time:" << totalHours << " hrs\n";
        cout << left << setw(20) << "Daily Average:" << averageHours << " hrs/day\n";
        cout << left << setw(20) << "Peak Performance:" << mostProductiveDay << " (" << maxHours << " hrs)\n";
        cout << "=========================================\n";
    }
};

// ==========================================
// 2. Menu-Driven Execution Engine
// ==========================================
int main() {
    ProductivityTracker tracker;
    int choice;

    // do-while loop ensures the menu evaluates at least once without stack overhead
    do {
        cout << "\n=== STUDENT PRODUCTIVITY TRACKER ===\n";
        cout << "1. Log Daily Study Hours\n";
        cout << "2. Generate Weekly Performance Report\n";
        cout << "3. Exit Application\n";
        cout << "Enter your choice (1-3): ";
        
        if (!(cin >> choice)) {
            cout << "\n[Error] Invalid choice type. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                tracker.logHours();
                break;
            case 2:
                tracker.generateReport();
                break;
            case 3:
                cout << "\nExiting Tracker. Stay productive and keep grinding!\n";
                break;
            default:
                cout << "\n[Invalid Option] Please select an integer between 1 and 3.\n";
        }
    } while (choice != 3);

    return 0;
}