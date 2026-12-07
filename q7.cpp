// Name: Waleed bin Ahmad
// Roll No: 2026-uam-5628

#include <iostream>
#include <iomanip>
#include <cassert>
#include <cstdlib>
using namespace std;

double readLitres(int hostel, int day) {
    double litres;
    do {
        cout << "Hostel " << hostel << ", day " << day << " litres: ";
        cin >> litres;
        if (!cin) {
            cout << "Invalid input\n";
            exit(0);
        }
        if (litres < 0 || litres > 20000) {
            cout << "Invalid: enter a value from 0 to 20000\n";
        }
    } while (litres < 0 || litres > 20000);
    return litres;
}

double averageOf(double total, int days) {
    return total / days;
}

void updatePeak(double litres, int day, double &peakLitres, int &peakDay) {
    if (litres > peakLitres) {
        peakLitres = litres;
        peakDay = day;
    }
}

bool isOverLimit(double average, double limit = 4000.0) {
    return average > limit;
}

int main() {
    assert(averageOf(28000, 7) == 4000);
    assert(isOverLimit(4000) == false);
    assert(isOverLimit(4000.5) == true);
    assert(isOverLimit(4500, 5000) == false);

    double campusTotal = 0;
    double highestWeeklyTotal = -1;
    int highestHostel = 1;

    for (int hostel = 1; hostel <= 3; hostel++) {
        double hostelTotal = 0;
        double peakLitres = -1;
        int peakDay = 1;

        for (int day = 1; day <= 7; day++) {
            double litres = readLitres(hostel, day);
            hostelTotal += litres;
            updatePeak(litres, day, peakLitres, peakDay);
        }

        double average = averageOf(hostelTotal, 7);
        campusTotal += hostelTotal;

        cout << fixed << setprecision(2);
        cout << "\nHostel " << hostel
             << ": total " << hostelTotal << " L"
             << ", average " << average << " L"
             << ", peak day " << peakDay << " (" << peakLitres << " L), ";

        if (isOverLimit(average)) cout << "OVER LIMIT\n";
        else cout << "Within limit\n";

        if (hostelTotal > highestWeeklyTotal) {
            highestWeeklyTotal = hostelTotal;
            highestHostel = hostel;
        }
    }

    cout << "\nCampus total: " << campusTotal << " L\n";
    cout << "Highest weekly use: Hostel " << highestHostel << '\n';
    return 0;
}