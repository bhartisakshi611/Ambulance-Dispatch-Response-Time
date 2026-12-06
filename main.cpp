#include <iostream>
#include <cmath>
#include <string>

using namespace std;

struct Location {
    double x;
    double y;

    Location(double xCoord = 0.0, double yCoord = 0.0) {
        x = xCoord;
        y = yCoord;
    }

    double distanceTo(const Location& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return sqrt(dx * dx + dy * dy);
    }
};

class NoAmbulanceException {
private:
    string message;

public:
    NoAmbulanceException(const string& msg) {
        message = msg;
    }

    string getMessage() const {
        return message;
    }
};


class Ambulance {
private:
    string id;
    string type;
    Location baseLocation;
    double speed;
    bool isAvailable;

public:
    Ambulance() {
        id = "";
        type = "Basic";
        baseLocation = Location(0.0, 0.0);
        speed = 40.0;
        isAvailable = true;
    }

    Ambulance(const string& ambId, const string& ambType, const Location& loc, double ambSpeed, bool available = true) {
        id = ambId;
        type = ambType;
        baseLocation = loc;
        speed = (ambSpeed > 0.0) ? ambSpeed : 40.0;
        isAvailable = available;
    }

    string getId() const { return id; }
    string getType() const { return type; }
    Location getBaseLocation() const { return baseLocation; }
    double getSpeed() const { return speed; }
    bool getAvailability() const { return isAvailable; }

    void markBusy() {
        isAvailable = false;
    }

    void markFree() {
        isAvailable = true;
    }

    void displayInfo() const {
        cout << id << " | Type: " << type
             << " | Base: (" << baseLocation.x << ", " << baseLocation.y << ")"
             << " | Speed: " << speed
             << " | Status: " << (isAvailable ? "Free" : "Busy") << endl;
    }
};

int main() {
    Ambulance fleet[5] = {
        Ambulance("AMB-101", "Basic", Location(2.0, 3.0), 40.0, true),
        Ambulance("AMB-102", "ICU", Location(8.0, 6.0), 50.0, true),
        Ambulance("AMB-103", "Basic", Location(15.0, 12.0), 45.0, true),
        Ambulance("AMB-104", "ICU", Location(4.0, 14.0), 55.0, true),
        Ambulance("AMB-105", "Basic", Location(10.0, 2.0), 40.0, true)
    };

    cout << "Ambulance Fleet Status:" << endl;
    for (int i = 0; i < 5; i++) {
        fleet[i].displayInfo();
    }

    fleet[0].markBusy();
    cout << "\nAMB-101 dispatch ke baad:" << endl;
    fleet[0].displayInfo();

    fleet[0].markFree();
    cout << "Call complete hone ke baad:" << endl;
    fleet[0].displayInfo();

    return 0;
}