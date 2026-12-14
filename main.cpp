#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <iomanip>

using namespace std;

// Represents a 2D grid coordinate and calculates Euclidean distance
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

// Custom exception thrown when no suitable free ambulance is available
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

// Stores details and availability status of an individual ambulance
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

struct DispatchRecord {
    string callId;
    string ambulanceId;
    string requiredType;
    double distance;
    double responseTimeMinutes;
    bool dispatched;
    string statusNote;
};

class ControlRoom {
private:
    static const int MAX_AMBULANCES = 20;
    static const int MAX_CALLS = 50;

    Ambulance fleet[MAX_AMBULANCES];
    int ambulanceCount;

    DispatchRecord logs[MAX_CALLS];
    int logCount;

public:
    ControlRoom() {
        ambulanceCount = 0;
        logCount = 0;
    }

    bool loadAmbulances(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin.is_open()) {
            cout << "Error: Unable to open file '" << filename << "'." << endl;
            return false;
        }

        ambulanceCount = 0;
        string id, type;
        double x, y, speed;

        while (ambulanceCount < MAX_AMBULANCES && (fin >> id >> type >> x >> y >> speed)) {
            if (speed <= 0.0) {
                continue;
            }
            fleet[ambulanceCount] = Ambulance(id, type, Location(x, y), speed, true);
            ambulanceCount++;
        }

        fin.close();
        return ambulanceCount > 0;
    }

    // Overloaded dispatch 1: Nearest free ambulance regardless of type
    int dispatch(const Location& callLoc, double& outDistance, double& outResponseTime) {
        int bestIndex = -1;
        double minDist = 1e18;

        for (int i = 0; i < ambulanceCount; i++) {
            if (fleet[i].getAvailability()) {
                double d = fleet[i].getBaseLocation().distanceTo(callLoc);
                if (d < minDist) {
                    minDist = d;
                    bestIndex = i;
                }
            }
        }

        if (bestIndex == -1) {
            throw NoAmbulanceException("No free ambulance available.");
        }

        fleet[bestIndex].markBusy();
        outDistance = minDist;
        outResponseTime = (minDist / fleet[bestIndex].getSpeed()) * 60.0;
        return bestIndex;
    }

    // Overloaded dispatch 2: Nearest free ambulance matching required type
    int dispatch(const Location& callLoc, const string& requiredType, double& outDistance, double& outResponseTime) {
        if (requiredType == "ANY" || requiredType == "any") {
            return dispatch(callLoc, outDistance, outResponseTime);
        }

        int bestIndex = -1;
        double minDist = 1e18;

        for (int i = 0; i < ambulanceCount; i++) {
            if (fleet[i].getAvailability() && fleet[i].getType() == requiredType) {
                double d = fleet[i].getBaseLocation().distanceTo(callLoc);
                if (d < minDist) {
                    minDist = d;
                    bestIndex = i;
                }
            }
        }

        if (bestIndex == -1) {
            throw NoAmbulanceException("No free ambulance available for type '" + requiredType + "'.");
        }

        fleet[bestIndex].markBusy();
        outDistance = minDist;
        outResponseTime = (minDist / fleet[bestIndex].getSpeed()) * 60.0;
        return bestIndex;
    }

    void completeCall(int ambulanceIndex) {
        if (ambulanceIndex >= 0 && ambulanceIndex < ambulanceCount) {
            fleet[ambulanceIndex].markFree();
        }
    }

    void processCalls(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin.is_open()) {
            cout << "Error: Unable to open file '" << filename << "'." << endl;
            return;
        }

        logCount = 0;
        string callId, reqType;
        double x, y;

        while (logCount < MAX_CALLS && (fin >> callId >> x >> y >> reqType)) {
            Location callLoc(x, y);
            double dist = 0.0, respMin = 0.0;

            DispatchRecord rec;
            rec.callId = callId;
            rec.requiredType = reqType;
            rec.distance = 0.0;
            rec.responseTimeMinutes = 0.0;
            rec.dispatched = false;
            rec.ambulanceId = "NONE";

            try {
                int idx = -1;
                if (reqType == "ANY" || reqType == "any") {
                    idx = dispatch(callLoc, dist, respMin);
                } else {
                    idx = dispatch(callLoc, reqType, dist, respMin);
                }

                rec.ambulanceId = fleet[idx].getId();
                rec.distance = dist;
                rec.responseTimeMinutes = respMin;
                rec.dispatched = true;
                rec.statusNote = "Dispatched & Released";

                cout << callId << " -> " << fleet[idx].getId()
                     << " (" << fleet[idx].getType() << ") | Dist: "
                     << fixed << setprecision(2) << dist
                     << " | ETA: " << respMin << " mins" << endl;

                completeCall(idx);
            } catch (const NoAmbulanceException& ex) {
                rec.statusNote = ex.getMessage();
                cout << callId << " -> Failed: " << ex.getMessage() << endl;
            }

            logs[logCount] = rec;
            logCount++;
        }

        fin.close();
    }

    void printResponseTable() const {
        cout << "\n================ RESPONSE TIME SUMMARY ================\n";
        cout << left << setw(10) << "Call ID"
             << setw(12) << "Req Type"
             << setw(12) << "Amb ID"
             << setw(12) << "Distance"
             << setw(15) << "Resp (mins)"
             << "Status\n";
        cout << "---------------------------------------------------------------\n";

        for (int i = 0; i < logCount; i++) {
            cout << left << setw(10) << logs[i].callId
                 << setw(12) << logs[i].requiredType
                 << setw(12) << logs[i].ambulanceId
                 << setw(12) << fixed << setprecision(2) << logs[i].distance
                 << setw(15) << fixed << setprecision(2) << logs[i].responseTimeMinutes
                 << logs[i].statusNote << "\n";
        }
        cout << "===============================================================\n";
    }
};

int main() {
    ControlRoom room;

    if (!room.loadAmbulances("ambulances.txt")) {
        return 1;
    }

    cout << "--- Emergency Call Dispatch Simulation ---\n";
    room.processCalls("calls.txt");
    room.printResponseTable();

    return 0;
}   
