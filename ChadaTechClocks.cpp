/*
 * Name: Rishawna Snow
 * Project: Chada Tech Clocks
 * Date: 2026
 * Description: This program displays two clocks at the same time:
 *              one in 12-hour format and one in 24-hour format.
 *              The user can add hours, minutes, or seconds through a menu.
 */

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Function declarations
void displayMenu();
void displayClocks(int hour, int minute, int second);
void addHour(int& hour);
void addMinute(int& hour, int& minute);
void addSecond(int& hour, int& minute, int& second);
int getValidNumber(string prompt, int minValue, int maxValue);

int main() {
    int hour;
    int minute;
    int second;
    int userChoice = 0;

    // Get the starting time from the user
    hour = getValidNumber("Enter the initial hour using 24-hour format (0-23): ", 0, 23);
    minute = getValidNumber("Enter the initial minute (0-59): ", 0, 59);
    second = getValidNumber("Enter the initial second (0-59): ", 0, 59);

    // Keep running until the user chooses to exit
    while (userChoice != 4) {
        displayClocks(hour, minute, second);
        displayMenu();

        userChoice = getValidNumber("Enter your choice: ", 1, 4);

        if (userChoice == 1) {
            addHour(hour);
        }
        else if (userChoice == 2) {
            addMinute(hour, minute);
        }
        else if (userChoice == 3) {
            addSecond(hour, minute, second);
        }
        else if (userChoice == 4) {
            cout << "Program ended. Goodbye!" << endl;
        }
    }

    return 0;
}

// Displays the menu options
void displayMenu() {
    cout << endl;
    cout << "**************************" << endl;
    cout << "* 1 - Add One Hour       *" << endl;
    cout << "* 2 - Add One Minute     *" << endl;
    cout << "* 3 - Add One Second     *" << endl;
    cout << "* 4 - Exit Program       *" << endl;
    cout << "**************************" << endl;
}

// Displays both clocks side by side
void displayClocks(int hour, int minute, int second) {
    int twelveHour;
    string meridiem;

    // Decide whether the time is AM or PM
    if (hour >= 12) {
        meridiem = "PM";
    }
    else {
        meridiem = "AM";
    }

    // Convert 24-hour time to 12-hour time
    twelveHour = hour % 12;

    if (twelveHour == 0) {
        twelveHour = 12;
    }

    cout << endl;
    cout << "**************************    **************************" << endl;
    cout << "*     12-Hour Clock      *    *     24-Hour Clock      *" << endl;
    cout << "*      ";

    cout << setfill('0') << setw(2) << twelveHour << ":"
        << setfill('0') << setw(2) << minute << ":"
        << setfill('0') << setw(2) << second << " " << meridiem;

    cout << "       *    *        ";

    cout << setfill('0') << setw(2) << hour << ":"
        << setfill('0') << setw(2) << minute << ":"
        << setfill('0') << setw(2) << second;

    cout << "        *" << endl;
    cout << "**************************    **************************" << endl;

    // Reset the fill character back to a space
    cout << setfill(' ');
}

// Adds one hour and resets to 0 after 23
void addHour(int& hour) {
    hour = hour + 1;

    if (hour > 23) {
        hour = 0;
    }
}

// Adds one minute and rolls over to the next hour after 59
void addMinute(int& hour, int& minute) {
    minute = minute + 1;

    if (minute > 59) {
        minute = 0;
        addHour(hour);
    }
}

// Adds one second and rolls over to the next minute after 59
void addSecond(int& hour, int& minute, int& second) {
    second = second + 1;

    if (second > 59) {
        second = 0;
        addMinute(hour, minute);
    }
}

// Validates number input from the user
int getValidNumber(string prompt, int minValue, int maxValue) {
    int number;

    cout << prompt;
    cin >> number;

    while (cin.fail() || number < minValue || number > maxValue) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input. Please enter a number between "
            << minValue << " and " << maxValue << ": ";
        cin >> number;
    }

    return number;
}