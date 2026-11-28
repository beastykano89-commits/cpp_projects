/*

Rooftop Solar Log
A household logs its rooftop solar system daily. Each line of solar_log.txt holds the day, the
energy (kWh) and the energy used (kWh), seperated by #. 

*/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

int readLog(string arrName[], double arrEnergy[], double arrUsed[], int maxDays)
{
    ifstream input_file;
    int count = 0;
    string line;

    input_file.open("C:\\Users\\beast\\OneDrive\\Documents\\solar_log.txt");

    if (input_file.fail())
    {
        cout << "Error while trying to open the file ):" << endl;
        return 0;
    }

    while (count < maxDays && getline(input_file, line))
    {
        if (line.empty())
            continue; // skip blank lines

        size_t firstHash = line.find('#');
        size_t secHash = (firstHash == string::npos) ? string::npos
                                                      : line.find('#', firstHash + 1);

        if (firstHash == string::npos || secHash == string::npos)
            continue; // skip malformed lines

        string day = line.substr(0, firstHash);
        string generated = line.substr(firstHash + 1, secHash - firstHash - 1);
        string used = line.substr(secHash + 1);

        arrName[count] = day;
        arrEnergy[count] = stod(generated);
        arrUsed[count] = stod(used);

        count++;
    }

    input_file.close();
    return count;
}


void writeReport(string arrName[], double arrEnergy[], double arrUsed[], int count)
{
    ofstream output_file;
    output_file.open("solar_report.txt", ios::out);

    double surplus = 0.0;

    for (int j = 0; j < count; j++)
    {
        surplus = arrEnergy[j] - arrUsed[j];

        output_file << setw(10) << left << arrName[j] << setw(5)
                    << fixed << setprecision(1) << surplus << endl;
    }
    cout << "Report written to solar_report.txt" << endl;
    output_file.close();
}


double calculateTotal(double *pointer, int numVal)
{
    double total = 0.0;

    for (int j = 0; j < numVal; j++)
    {
        total += *(pointer + j);
    }
    return total;
}


double findBestDay(double *pEnergy, int count, int &refVal)
{
    refVal = 0;
    if (count == 0)
        return 0.0;

    double highest = *pEnergy;

    for (int k = 1; k < count; k++)
    {
        if (*(pEnergy + k) > highest)
        {
            highest = *(pEnergy + k);
            refVal = k;
        }
    }
    return highest;
}


int countSurplusDays(double *pEnergy, double *pUsed, int count)
{
    int countSurplus = 0;   // <-- the key fix
    for (int k = 0; k < count; k++)
    {
        if (*(pEnergy + k) > *(pUsed + k))
        {
            countSurplus++;
        }
    }
    return countSurplus;
}


int main()
{
    const int MAX_DAYS = 10;

    string arrName[MAX_DAYS];
    double arrEnergy[MAX_DAYS];
    double arrUsed[MAX_DAYS];

    double *pEnergy = arrEnergy;
    double *pUsed = arrUsed;
    int refVal = 0;

    int count = readLog(arrName, arrEnergy, arrUsed, MAX_DAYS);
    if (count == 0)
    {
        cout << "No data to process." << endl;
        return 1;
    }

    writeReport(arrName, arrEnergy, arrUsed, count);

    cout << count << " days read from solar_log.txt" << endl;
    cout << setw(20) << left << "Day" << setw(12) << "Generated" << setw(9) << "Used" << endl;
    for (int k = 0; k < count; k++)
    {
        cout << setw(20) << left << arrName[k]
             << setw(12) << arrEnergy[k]
             << setw(10) << arrUsed[k] << endl;
    }
    cout << endl;

    double Best = findBestDay(pEnergy, count, refVal);

    cout << "Total generated: " << fixed << setprecision(1) << calculateTotal(pEnergy, count) << " kWh" << endl;
    cout << "Total used: " << fixed << setprecision(1) << calculateTotal(pUsed, count) << " kWh" << endl;
    cout << "Best day: " << arrName[refVal] << " (" << fixed << setprecision(1) << Best << " kWh)" << endl;
    cout << "Surplus days: " << countSurplusDays(pEnergy, pUsed, count) << " of " << count << endl;

    return 0;
}
