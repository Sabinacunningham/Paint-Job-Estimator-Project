// Paint Job Estimator Project.cpp : This file contains the 'main' function. Program execution begins and ends there.


#include <iostream>
#include <iomanip>
#include <cmath>   // for ceil()
using namespace std;

// Program-supplied constants
const double SQFT_PER_GALLON = 110.0;       // 1 gallon per 110 sq ft
const double HOURS_PER_SQFT = 8.0 / 110.0;  // 8 hours per 110 sq ft
const double LABOR_RATE = 25.0;             // $25 per hour

/*
 * getRooms()
 * Prompts the user to enter the number of rooms to be painted.
 * Preconditions: Number of rooms must be >= 1.
 * Postconditions: Returns the validated number of rooms.
 */
int getRooms() {
    int rooms;
    do {
        cout << "Enter the number of rooms to be painted (>= 1): ";
        cin >> rooms;
        if (rooms < 1) {
            cout << "Invalid input. Number of rooms must be at least 1.\n";
        }
    } while (rooms < 1);
    return rooms;
}

/*
 * getSqFt()
 * Prompts the user to enter the square footage of a room.
 * Preconditions: Square footage must be > 0.
 * Postconditions: Returns the validated square footage.
 */
double getSqFt() {
    double sqft;
    do {
        cout << "Enter the square feet of wall space for this room (> 0): ";
        cin >> sqft;
        if (sqft <= 0) {
            cout << "Invalid input. Square footage must be positive.\n";
        }
    } while (sqft <= 0);
    return sqft;
}

/*
 * getPricePerGallon()
 * Prompts the user to enter the price of paint per gallon.
 * Preconditions: Price must be >= $10.00.
 * Postconditions: Returns the validated price.
 */
double getPricePerGallon() {
    double price;
    do {
        cout << "Enter the price of paint per gallon (>= $10.00): ";
        cin >> price;
        if (price < 10.0) {
            cout << "Invalid input. Price must be at least $10.00.\n";
        }
    } while (price < 10.0);
    return price;
}

/*
 * gallonsForRoom()
 * Calculates the number of gallons required for a given square footage.
 * Input: square footage.
 * Output: Returns gallons required, rounded up to the next integer.
 */
int gallonsForRoom(double sqft) {
    return static_cast<int>(ceil(sqft / SQFT_PER_GALLON));
}

/*
 * displayEstimate()
 * Displays the final estimate including gallons, labor hours, paint cost,
 * labor cost, and total cost.
 * Input: paintCharge, gallonsNeeded, laborCharge, laborHours.
 * Postcondition: Writes the values to the monitor.
 */
void displayEstimate(double paintCharge, int gallonsNeeded,
    double laborCharge, double laborHours) {
    cout << fixed << setprecision(2);
    cout << "\n--- Paint Job Estimate ---\n";
    cout << "Gallons of paint required: " << gallonsNeeded << endl;
    cout << "Hours of labor required:   " << laborHours << endl;
    cout << "Cost of the paint:         $" << paintCharge << endl;
    cout << "Labor charges:             $" << laborCharge << endl;
    cout << "Total cost:                $" << (paintCharge + laborCharge) << endl;
}

/*
 * main()
 * Controls the program flow:
 * - Gets number of rooms
 * - For each room, gets square footage and paint price
 * - Calculates gallons, labor hours, paint cost, and labor cost
 * - Displays the final estimate
 */
int main() {
    double paintCharge = 0.0, laborCharge = 0.0;
    int gallonsNeeded = 0;
    double laborHours = 0.0;

    int numRooms = getRooms();

    for (int i = 0; i < numRooms; i++) {
        cout << "\n--- Room " << (i + 1) << " ---\n";
        double sqft = getSqFt();
        double paintPrice = getPricePerGallon();

        int gallons = gallonsForRoom(sqft);
        gallonsNeeded += gallons;

        paintCharge += gallons * paintPrice;

        double labor = sqft * HOURS_PER_SQFT;
        laborHours += labor;
        laborCharge += labor * LABOR_RATE;
    }

    displayEstimate(paintCharge, gallonsNeeded, laborCharge, laborHours);

    return 0;
}