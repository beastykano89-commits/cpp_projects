/* 
Situation: I am assisting a group of local entrepreneurs who operate weekly stalls at a Farmers Market. 
Each stall records the number of units sold and the price per unit for its products. 


Management requires an automated program to:

- Display detailed stall data 
- Generate a weekly revenue report with a 10% forecast for the next week 
- Assist with identifying stalls needing restock or performing exceptionally well

I am going to design/code a C++ program using arrays, pointers, pointer arithmetic, and 
functions to meet these requirements.


Three parallel arrays must be declared and populated in the program: 
- stalls - holds the stall names 
- units - holds the number of units sold 
- price - holds the price per unit 
These arrays must be populated by reading from a text file named stalldata.txt. 
All processing, looping, and function calls must be done using pointers and pointer arithmetic only - square bracket notation is not allowed inside any function.

*/

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <fstream>
#include <limits>
using namespace std;

int readDataFromFile(string *arrStalls, int *arrUnits, double *arrPrice, int SIZE);
void displayData(string *arrStalls, int *arrUnits, double *arrPrice, int count);
void displayMenu();
void compileSummaryWithForecast(string *arrStalls, int *arrUnits, double *arrPrice, int count);
void listBelowRestock(string *arrStalls, int *arrUnits, double *arrPrice, int count, int threshold);
void findByPrefix(string *arrStalls, int *arrUnits, double *arrPrice, int count, string prefix);
string toLower(string s);

int main()
{
    cout << "=== FARMERS MARKET REPORT ===" << endl;

    const int ARR_SIZE = 30;
    string arrStalls[ARR_SIZE];
    int arrUnits[ARR_SIZE];
    double arrPrice[ARR_SIZE];

    int threshold;
    string prefix;

    int count = readDataFromFile(arrStalls, arrUnits, arrPrice, ARR_SIZE);

    int choice = -1;

    while (choice != 0)
    {
        displayMenu();
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            // user typed something that isn't a number
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input. Please enter a number.\n" << endl;
            choice = -1;
            continue;
        }
        cout << endl;

        switch (choice)
        {
            case 1:
                displayData(arrStalls, arrUnits, arrPrice, count);
                cout << endl;
                break;

            case 2:
                compileSummaryWithForecast(arrStalls, arrUnits, arrPrice, count);
                cout << endl;
                break;

            case 3:
                cout << "Enter restock threshold (units): ";
                if (!(cin >> threshold))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid threshold." << endl << endl;
                    break;
                }
                listBelowRestock(arrStalls, arrUnits, arrPrice, count, threshold);
                break;

            case 4:
                cout << "Enter stall name prefix to search: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, prefix);
                findByPrefix(arrStalls, arrUnits, arrPrice, count, prefix);
                cout << endl;
                break;

            case 0:
                cout << "Exiting program. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl << endl;
                break;
        }
    }
    return 0;
}

void displayMenu()
{
    cout << "---------------- MENU ----------------" << endl;
    cout << "1. Display stall data" << endl;
    cout << "2. Summary of revenue with forecast" << endl;
    cout << "3. List stalls below restock threshold" << endl;
    cout << "4. Find stalls by prefix" << endl;
    cout << "0. Exit" << endl;
    cout << endl;
}

string toLower(string s)
{
    for (size_t i = 0; i < s.length(); i++)
        s[i] = tolower(static_cast<unsigned char>(s[i]));
    return s;
}

void displayData(string *arrStalls, int *arrUnits, double *arrPrice, int count)
{
    cout << "========= STALL DATA ==========" << endl;
    cout << left << setw(15) << "Stall Name"
         << right << setw(10) << "Units"
         << setw(15) << "Price (R.c)" << endl;
    cout << "---------------------------------------" << endl;

    for (int k = 0; k < count; k++)
    {
        cout << left << setw(15) << *(arrStalls + k)
             << right << setw(10) << *(arrUnits + k)
             << setw(15) << fixed << setprecision(2) << *(arrPrice + k) << endl;
    }
}

int readDataFromFile(string *arrStalls, int *arrUnits, double *arrPrice, int SIZE)
{
    int count = 0;            
    string line;

    ifstream inputFile;
    inputFile.open("C:\\Users\\beast\\Downloads\\stalldata.txt");

    if (inputFile.fail())
    {
        cout << "An error has occurred while trying to open the file" << endl;
        return 0;     
    }

    while (count < SIZE && getline(inputFile, line))
    {
        size_t dashPos = line.find('-');
        size_t ampPos = line.find('@');

        // skip blank or badly formatted lines
        if (dashPos == string::npos || ampPos == string::npos || ampPos < dashPos)
            continue;

        string stallName = line.substr(0, dashPos);
        // substr's 2nd argument is a LENGTH, not an end position
        string unitNum = line.substr(dashPos + 1, ampPos - dashPos - 1);
        string price = line.substr(ampPos + 1);

        try
        {
            int units = stoi(unitNum);
            double p = stod(price);

            *(arrStalls + count) = stallName;
            *(arrUnits + count) = units;
            *(arrPrice + count) = p;
            count++;
        }
        catch (...)
        {
            // number conversion failed, skip this line
            continue;
        }
    }

    cout << "Data has been loaded successfully" << endl << endl;

    inputFile.close();
    return count;
}

void compileSummaryWithForecast(string *arrStalls, int *arrUnits, double *arrPrice, int count)
{
    double revenue = 0.0;
    double forecast = 0.0;
    double total_rev = 0.0;
    double total_fore = 0.0;
    double high_rev = 0.0;
    double high_price = 0.0;
    int high_unit = 0;
    string high_stall;

    cout << "========= REVENUE SUMMARY ==========" << endl;
    cout << left << setw(15) << "Stall Name"
         << right << setw(15) << "Revenue (R.c)"
         << setw(18) << "Forecast (+10%)" << endl;
    cout << "----------------------------------------------" << endl;

    for (int j = 0; j < count; j++)
    {
        revenue = *(arrUnits + j) * *(arrPrice + j);
        forecast = revenue * 1.10;

        cout << left << setw(15) << *(arrStalls + j)
             << right << fixed << setprecision(2)
             << setw(15) << revenue
             << setw(18) << forecast << endl;

        total_rev += revenue;
        total_fore += forecast;

        if (revenue > high_rev)
        {
            high_rev = revenue;
            high_stall = *(arrStalls + j);
            high_unit = *(arrUnits + j);
            high_price = *(arrPrice + j);
        }
    }

    cout << "----------------------------------------------" << endl;
    cout << left << setw(15) << "TOTAL"
         << right << fixed << setprecision(2)
         << setw(15) << total_rev
         << setw(18) << total_fore << endl;
    cout << endl;

    if (count > 0)
    {
        cout << "Top revenue stall: " << high_stall << " - " << high_unit
             << " @ R" << fixed << setprecision(2) << high_price
             << " - Revenue: R" << high_rev << endl;
    }
}

void listBelowRestock(string *arrStalls, int *arrUnits, double *arrPrice, int count, int threshold)
{
    int countThresh = 0;

    cout << endl;
    cout << "Stalls below restock threshold:" << endl;
    for (int k = 0; k < count; k++)
    {
        if (*(arrUnits + k) < threshold)
        {
            cout << "- " << *(arrStalls + k)
                 << " (" << *(arrUnits + k) << " units)" << endl;
            countThresh++;
        }
    }

    cout << endl;
    cout << "Total stalls below threshold: " << countThresh << endl;
    cout << endl;
}

void findByPrefix(string *arrStalls, int *arrUnits, double *arrPrice, int count, string prefix)
{
    string lowerPrefix = toLower(prefix);
    int matches = 0;

    cout << "Stalls starting with \"" << prefix << "\":" << endl;
    cout << "----------------------------------------------------------" << endl;
    cout << left << setw(15) << "Stall Name"
         << right << setw(8) << "Units"
         << setw(15) << "Price (R.c)"
         << setw(16) << "Revenue (R.c)" << endl;
    cout << "----------------------------------------------------------" << endl;

    for (int k = 0; k < count; k++)
    {
        string name = *(arrStalls + k);

        // compare using the prefix's real length (was hard-coded to 2)
        if (name.length() >= lowerPrefix.length() &&
            toLower(name.substr(0, lowerPrefix.length())) == lowerPrefix)
        {
            cout << left << setw(15) << name
                 << right << setw(8) << *(arrUnits + k)
                 << setw(15) << fixed << setprecision(2) << *(arrPrice + k)
                 << setw(16) << *(arrPrice + k) * *(arrUnits + k) << endl;
            matches++;
        }
    }

    if (matches == 0)
    {
        cout << "No stalls found with prefix \"" << prefix << "\"." << endl;
    }
}
