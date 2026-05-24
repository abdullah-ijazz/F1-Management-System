#include <iostream>
#include <vector>        // STL Requirement
#include <algorithm>     // STL Requirement
#include <iomanip>       // For the UI formatting
#include <s m tring>

using namespace std;

// --- MAC TERMINAL STYLING ---
#define RESET       "\033[0m"        //constants to modify terminal styling
#define BOLDCYAN    "\033[1m\033[36m"
#define BOLDGREEN   "\033[1m\033[32m"
#define BOLDRED     "\033[1m\033[31m"
#define BOLDYELLOW  "\033[1m\033[33m"
#define WHITE       "\033[37m"
#define CLEAR       "\033[2J\033[1;1H"


//BASE CLASS (Encapsulation)
class Driver {
protected:
    string name;
    int carNumber;
    string teamName;
    float lapTime;
    float pitStopTime; 
    int points;
    bool polePosition;
    bool dnf;

public:
    // Constructor with default values
    Driver(string n = "", int c = 0, string t = "", float l = 0,
           float pit = 0, bool pole = false, bool d = false)
        : name(n), carNumber(c), teamName(t), lapTime(l), 
          pitStopTime(pit), polePosition(pole), dnf(d), points(0) {}

    // VIRTUAL DESTRUCTOR: Vital for cleaning up derived classes via pointers
    virtual ~Driver() {}     //for late binding (bind pointer to functions late)

    //VIRTUAL FUNCTION: The foundation of Polymorphism
    virtual void calculatePoints() {
        if (dnf) { points = 0; return; }

        // Basic points system from your original code
        if (lapTime < 90) points = 25;
        else if (lapTime < 100) points = 18;
        else points = 10;

        // Fastest Lap Bonus (88 sec)
        if (lapTime < 88) points += 5;

        // Pole Position Bonus
        if (polePosition) points += 3;
    }

    //OPERATOR OVERLOADING: Used by STL sort to compare drivers
    bool operator>(const Driver& d) const {
        return lapTime < d.lapTime; // Lower time is "greater" performance
    }

    //FRIEND FUNCTION DECLARATION
    friend void displayRanking(const Driver& d);

    // Getters for the UI and Sorting
    float getLapTime() const { return lapTime; }
    string getName() const { return name; }
    string getTeam() const { return teamName; }
    int getPoints() const { return points; }
    bool isDNF() const { return dnf; }
};

//INHERITANCE: DERIVED CLASSES


class RookieDriver : public Driver {
public:
    using Driver::Driver; // Use Base Constructor

    //FUNCTION OVERRIDING: Custom points for Rookies
    void calculatePoints() override {
        if (dnf) { points = 0; return; }

        // Rookie specific logic from your original code
        if (lapTime < 90) points = 30;
        else if (lapTime < 100) points = 20;
        else points = 12;

        if (lapTime < 88) points += 5;
        if (polePosition) points += 3;
    }
};

class ProDriver : public Driver {
public:
    using Driver::Driver;

    //FUNCTION OVERRIDING: Custom points for Pros
    void calculatePoints() override {
        if (dnf) { points = 0; return; }

        if (lapTime < 90) points = 25;
        else if (lapTime < 100) points = 18;
        else points = 10;

        if (lapTime < 88) points += 5;
        if (polePosition) points += 3;
    }
};


//FRIEND FUNCTION: Accesses protected members
void displayRanking(const Driver& d) {
    // This is a "Friend" because it touches d.name and d.points directly
    cout << WHITE << " [Analysis: " << d.name << " achieved " << d.points << " pts]" << RESET << endl;
}

// INTERFACE LOGIC
void renderDashboard(const vector<Driver*>& leaderboard) {
    cout << CLEAR;
    cout << BOLDCYAN << "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓" << RESET << endl;
    cout << BOLDCYAN << "┃                FORMULA 1 GRID - FINAL RACE RESULTS               ┃" << RESET << endl;
    cout << BOLDCYAN << "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛" << RESET << endl;

    cout << BOLDYELLOW << left 
         << setw(6)  << "POS" 
         << setw(18) << "DRIVER" 
         << setw(15) << "TEAM" 
         << setw(12) << "LAP TIME" 
         << setw(10) << "SEC(INT)" // Column for explicit casting
         << "POINTS" << RESET << endl;
    cout << WHITE << "--------------------------------------------------------------------------" << RESET << endl;

    for (int i = 0; i < leaderboard.size(); i++) {
        string rowColor = (i == 0) ? BOLDGREEN : WHITE;
        
        //EXPLICIT TYPE CASTING: Converting float to int for the "Rounded" column
        int roundedSec = (int)leaderboard[i]->getLapTime();

        string status = leaderboard[i]->isDNF() ? (string(BOLDRED) + "DNF") : "FIN";
        
        cout << rowColor << left 
             << setw(6)  << (to_string(i + 1) + ".")
             << setw(18) << leaderboard[i]->getName()
             << setw(15) << leaderboard[i]->getTeam()
             << setw(12) << fixed << setprecision(2) << leaderboard[i]->getLapTime()
             << setw(10) << roundedSec 
             << leaderboard[i]->getPoints() << RESET << endl;
             
        // Call the Friend Function for extra detail
        displayRanking(*leaderboard[i]);
    }
}

int main() {
    //STL VECTOR: Storing pointers for Polymorphism
    vector<Driver*> raceGrid;
    int n;

    cout << BOLDCYAN << ">>> F1 MANAGEMENT SYSTEM INITIALIZED\n" << RESET;
    cout << "Enter number of drivers on grid: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        string name, team;
        int carNo, type;
        float lap, pit;
        bool pole, dnfStatus;

        cout << BOLDYELLOW << "\n--- Entry for Car #" << i + 1 << " ---" << RESET << endl;
        cout << "Name: "; cin >> name;
        cout << "Car Number: "; cin >> carNo;
        cout << "Team Name: "; cin >> team;
        cout << "Lap Time: "; cin >> lap;
        cout << "Pit Stop Time: "; cin >> pit;
        cout << "Pole Position (1=Yes, 0=No): "; cin >> pole;
        cout << "DNF Status (1=Yes, 0=No): "; cin >> dnfStatus;
        cout << "Driver Category (1=Rookie, 2=Pro): "; cin >> type;

        //POLYMORPHISM: Decide object type at runtime
        if (type == 1) 
            raceGrid.push_back(new RookieDriver(name, carNo, team, lap, pit, pole, dnfStatus));
        else 
            raceGrid.push_back(new ProDriver(name, carNo, team, lap, pit, pole, dnfStatus));
        
        raceGrid.back()->calculatePoints();
    }

    //STL SORT: Using a Lambda and our Overloaded Operator
    sort(raceGrid.begin(), raceGrid.end(), [](Driver* a, Driver* b) {
        if (a->isDNF()) return false;
        if (b->isDNF()) return true;
        // Uses the Overloaded '>' operator from the Driver class
        return (*a > *b); 
    });

    // DISPLAY THE INTERFACE
    renderDashboard(raceGrid);

    // Operator Overloading demonstration for the Winner
    if (raceGrid.size() >= 2 && (*raceGrid[0] > *raceGrid[1])) {
        cout << BOLDGREEN << "\nWINNER CONFIRMED: " << raceGrid[0]->getName() << RESET << endl;
    }

    // MEMORY MANAGEMENT: Cleaning up our pointers
    for (auto d : raceGrid) delete d;
    
    cout << "\nTelemetry stream ended. Press Enter to shutdown.";
    cin.ignore(); cin.get();
    
    return 0;
}