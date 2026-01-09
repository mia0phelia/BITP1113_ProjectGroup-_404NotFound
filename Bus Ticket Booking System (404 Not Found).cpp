/*
====================================================
Course Code : BITP1113/BAXU1113
Project Group : 404 Not Found

Group Members:
1. FARAH AFIQAH BINTI MOHD AMIRON   (B152510186)
2. NUR ALEEYA BINTI MOHD FAIZAL     (B152510169)
3. NURFAQIHAH SAMSUDIN              (B152510378)
4. SABREENA BEDAH BINTI MOHD DAUD   (B152510176)
====================================================

*/#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

const int MAX_TICKETS = 5;     // max tickets per booking
const int TOTAL_SEATS = 40;    // available seats per destination
const int NUM_DEST = 10;
const int MAX_BOOKINGS = 50;

struct Booking {
    int id;
    string name;
    string phone;
    int destIndex;
    int tickets;
    double total;
};

void showDestinations(const string dest[], const double price[]) {
    cout << "\nDestinations:\n";
    for (int i = 0; i < NUM_DEST; i++) {
        cout << (i + 1) << ") " << dest[i]
            << " - RM " << fixed << setprecision(2) << price[i] << "\n";
    }
}

void viewSeats(const string dest[], const int seatsLeft[]) {
    cout << "\n----- AVAILABLE SEATS (Total " << TOTAL_SEATS << ") -----\n";
    for (int i = 0; i < NUM_DEST; i++) {
        cout << (i + 1) << ") " << dest[i]
            << " | Seats left: " << seatsLeft[i] << "\n";
    }
    cout << "---------------------------------------\n";
}

void printReceipt(const Booking& b, const string dest[], const double price[]) {
    cout << "\n----- BOOKING RECEIPT -----\n";
    cout << "Booking ID  : " << b.id << "\n";
    cout << "Name        : " << b.name << "\n";
    cout << "Phone       : " << b.phone << "\n";
    cout << "Destination : " << dest[b.destIndex] << "\n";
    cout << "Tickets     : " << b.tickets << "\n";
    cout << "Total Price : RM " << fixed << setprecision(2) << b.total << "\n";
    cout << "---------------------------\n";
}

void newBooking(Booking& b, int id,
    const string dest[], const double price[],
    int seatsLeft[]) {

    cout << "\nEnter your name: ";
    getline(cin, b.name);

    cout << "Enter your phone number: ";
    getline(cin, b.phone);

    showDestinations(dest, price);

    cout << "Choose destination (1-" << NUM_DEST << "): ";
    cin >> b.destIndex;
    b.destIndex--;

    if (b.destIndex < 0) b.destIndex = 0;
    if (b.destIndex >= NUM_DEST) b.destIndex = NUM_DEST - 1;

    cout << "Number of tickets (max " << MAX_TICKETS << "): ";
    cin >> b.tickets;

    if (b.tickets < 1) b.tickets = 1;
    if (b.tickets > MAX_TICKETS) b.tickets = MAX_TICKETS;

    // check available seats
    if (b.tickets > seatsLeft[b.destIndex]) {
        cout << "\nNot enough seats available!\n";
        cout << "Seats left: " << seatsLeft[b.destIndex] << "\n";
        cout << "Booking cancelled.\n";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        b.tickets = 0;
        return;
    }

    seatsLeft[b.destIndex] -= b.tickets;

    b.id = id;
    b.total = b.tickets * price[b.destIndex];

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void viewAll(const Booking bookings[], int count, const string dest[]) {
    if (count == 0) {
        cout << "\nNo bookings yet.\n";
        return;
    }

    cout << "\n--- ALL BOOKINGS ---\n";
    for (int i = 0; i < count; i++) {
        cout << bookings[i].id << " | "
            << bookings[i].name << " | "
            << dest[bookings[i].destIndex] << " | "
            << bookings[i].tickets << " ticket(s)\n";
    }
}

int main() {
    string destinations[NUM_DEST] = {
        "Terminal Bersepadu Selatan(TBS)",
        "Terminal Bas Larkin",
        "Terminal Bus Butterworth",
        "Terminal Bas Aman Jaya",
        "Terminal Bas Kuantan",
        "Terminal Bas Kuala Terengganu",
        "Terminal Bas Kota Bharu",
        "Terminal Bas Alor Setar",
        "Terminal Bas Kangar",
        "Terminal Bas Seremban"
    };

    double prices[NUM_DEST] = { 12.00, 22.00, 55.00, 43.00, 35.00, 55.00, 55.00, 68.00, 75.00, 9.00 };

    int seatsLeft[NUM_DEST];
    for (int i = 0; i < NUM_DEST; i++) {
        seatsLeft[i] = TOTAL_SEATS;
    }

    Booking bookings[MAX_BOOKINGS];
    int count = 0;
    int nextID = 1001;
    int choice;

    do {
        cout << "\n=== BUS TICKET BOOKING SYSTEM ===\n";
        cout << "1) New Booking\n";
        cout << "2) View All Bookings\n";
        cout << "3) View Seats\n";
        cout << "4) Exit\n";
        cout << "Choose: ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            if (count >= MAX_BOOKINGS) {
                cout << "Booking list full!\n";
            }
            else {
                newBooking(bookings[count], nextID, destinations, prices, seatsLeft);
                if (bookings[count].tickets > 0) {
                    printReceipt(bookings[count], destinations, prices);
                    count++;
                    nextID++;
                }
            }
        }
        else if (choice == 2) {
            viewAll(bookings, count, destinations);
        }
        else if (choice == 3) {
            viewSeats(destinations, seatsLeft);
        }

    } while (choice != 4);

    cout << "\nThank you for using our service, enjoy your trip ^^ Bye!\n";
    return 0;
}
