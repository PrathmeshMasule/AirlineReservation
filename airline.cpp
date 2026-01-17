#include <bits/stdc++.h>
using namespace std;

/* ===================== Passenger ===================== */
class Passenger {
public:
    int id;
    string name;
    bool isVIP;

    Passenger() {}

    Passenger(int id, string name, bool isVIP) {
        this->id = id;
        this->name = name;
        this->isVIP = isVIP;
    }
};

/* ===================== Seat ===================== */
class Seat {
public:
    bool booked;
    int passengerId;

    Seat() {
        booked = false;
        passengerId = -1;
    }
};

/* ===================== Flight ===================== */
class Flight {
    vector<vector<Seat>> seats;   // 2D seating arrangement

    // VIP first (true > false), then smaller ID first
    priority_queue<pair<bool,int>> waitlist;

    unordered_map<int, Passenger> passengers;

public:
    Flight(int rows, int cols) {
        seats.resize(rows, vector<Seat>(cols));
    }

    /* -------- Book Seat -------- */
    bool bookSeat(Passenger p) {
        for (int i = 0; i < seats.size(); i++) {
            for (int j = 0; j < seats[0].size(); j++) {
                if (!seats[i][j].booked) {
                    seats[i][j].booked = true;
                    seats[i][j].passengerId = p.id;
                    passengers[p.id] = p;

                    cout << "Seat booked for " << p.name
                         << " at Row " << i + 1
                         << ", Seat " << j + 1 << endl;
                    return true;
                }
            }
        }

        // Flight full → add to waitlist
        waitlist.push({p.isVIP, -p.id});
        passengers[p.id] = p;

        cout << "Flight full. Passenger added to waitlist.\n";
        return false;
    }

    /* -------- Cancel Seat -------- */
    void cancelSeat(int passengerId) {
        for (int i = 0; i < seats.size(); i++) {
            for (int j = 0; j < seats[0].size(); j++) {
                if (seats[i][j].passengerId == passengerId) {
                    seats[i][j].booked = false;
                    seats[i][j].passengerId = -1;

                    cout << "Seat cancelled for Passenger ID "
                         << passengerId << endl;

                    passengers.erase(passengerId);

                    // Assign seat to waitlisted passenger
                    if (!waitlist.empty()) {
                        int nextId = -waitlist.top().second;
                        waitlist.pop();

                        Passenger p = passengers[nextId];
                        bookSeat(p);
                    }
                    return;
                }
            }
        }
        cout << "Passenger not found.\n";
    }

    /* -------- Show Statistics -------- */
    void showStats() {
        int booked = 0;
        for (auto &row : seats)
            for (auto &seat : row)
                if (seat.booked) booked++;

        int totalSeats = seats.size() * seats[0].size();

        cout << "\n---- Flight Statistics ----\n";
        cout << "Total Seats     : " << totalSeats << endl;
        cout << "Booked Seats    : " << booked << endl;
        cout << "Available Seats : " << totalSeats - booked << endl;
        cout << "Waitlist Size   : " << waitlist.size() << endl;
    }
};

/* ===================== Main ===================== */
int main() {
    Flight flight(5, 6); // 5 rows, 6 seats per row
    int choice;

    while (true) {
        cout << "\n====== Airline Reservation System ======\n";
        cout << "1. Book Seat\n";
        cout << "2. Cancel Seat\n";
        cout << "3. Show Flight Statistics\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 4) {
            cout << "Exiting system...\n";
            break;
        }

        if (choice == 1) {
            int id;
            string name;
            int vip;

            cout << "Enter Passenger ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin >> name;
            cout << "VIP? (1 = Yes, 0 = No): ";
            cin >> vip;

            flight.bookSeat(Passenger(id, name, vip));
        }
        else if (choice == 2) {
            int id;
            cout << "Enter Passenger ID to cancel: ";
            cin >> id;
            flight.cancelSeat(id);
        }
        else if (choice == 3) {
            flight.showStats();
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
