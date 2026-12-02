//Weekly Cardio
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// Global Constants
const int DAYS_IN_WEEK = 7;
const string DAY_NAMES[DAYS_IN_WEEK] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

// Function Prototypes
int getValidatedInt(string prompt, int minVal, int maxVal);
double getValidatedDouble(string prompt, double minVal, double maxVal);
void logWeeklyRuns(int mins[], double miles[], int intensity[], int size);
void displayWeeklySummary(const int mins[], const double miles[], const int intensity[], int size, double milesGoal);

int main() 
{
    int durationMins[DAYS_IN_WEEK];
    double milesRan[DAYS_IN_WEEK];
    int intensityLevel[DAYS_IN_WEEK];
    double weeklyMilesGoal;

    // Weekly Miles Goal
    weeklyMilesGoal = getValidatedDouble("Enter your weekly miles ran goal (1.0 - 200.0): ", 1.0, 200.0);

    // Loop for 7 days of the week
    logWeeklyRuns(durationMins, milesRan, intensityLevel, DAYS_IN_WEEK);

    // Display summary and goal status
    displayWeeklySummary(durationMins, milesRan, intensityLevel, DAYS_IN_WEEK, weeklyMilesGoal);

    return 0;
}

// Helper function
int getValidatedInt(string prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        } else {
            cout << "Invalid input. Enter a whole number between " << minVal << " and " << maxVal << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

double getValidatedDouble(string prompt, double minVal, double maxVal) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        } else {
            cout << "Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Log miles ran, duration, and intensity
void logWeeklyRuns(int mins[], double miles[], int intensity[], int size) {
    cout << "\nEnter your outdoor run stats for each day (enter 0 miles for a rest day).\n";

    for (int i = 0; i < size; i++) {
        cout << "\n--- " << DAY_NAMES[i] << " ---\n";
        miles[i] = getValidatedDouble("Miles ran (0.0 - 50.0): ", 0.0, 50.0);

        if (miles[i] == 0.0) {
            // Automatically record 0 duration and rest intensity if 0 miles were run
            mins[i] = 0;
            intensity[i] = 0;
            cout << "Logged as a Rest Day.\n";
        } else {
            mins[i] = getValidatedInt("Duration in minutes (1 - 300): ", 1, 300);
            cout << "Intensity Levels: 1 = Low, 2 = Moderate, 3 = High\n";
            intensity[i] = getValidatedInt("Intensity level (1-3): ", 1, 3);
        }
    }
}

// Displays the 7-day table, total miles, total duration, and goal status
void displayWeeklySummary(const int mins[], const double miles[], const int intensity[], int size, double milesGoal) {
    double totalMiles = 0.0;
    int totalMinutes = 0;

    cout << "\n=============== WEEKLY SUMMARY ===============\n";
    cout << left << setw(14) << "Day" 
         << setw(12) << "Miles" 
         << setw(14) << "Duration" 
         << "Intensity\n";
    cout << "----------------------------------------------------------\n";
    cout << fixed << setprecision(1);

    for (int i = 0; i < size; i++) {
        string intensityLabel = "Rest";
        if (intensity[i] == 1) intensityLabel = "Low";
        else if (intensity[i] == 2) intensityLabel = "Moderate";
        else if (intensity[i] == 3) intensityLabel = "High";

        cout << left << setw(14) << DAY_NAMES[i]
             << setw(12) << miles[i]
             << setw(14) << (to_string(mins[i]) + " min")
             << intensityLabel << "\n";

        totalMiles += miles[i];
        totalMinutes += mins[i];
    }

    cout << "==========================================================\n";
    cout << "Total Miles Ran:  " << totalMiles << " / " << milesGoal << " miles\n";
    cout << "Total Duration:   " << totalMinutes << " minutes\n";

    if (totalMiles >= milesGoal) {
        cout << "Goal Status:      GOAL MET! You hit your weekly mileage target.\n";
    } else {
        cout << "Goal Status:      " << (milesGoal - totalMiles) << " miles remaining to reach your goal.\n";
    }
}