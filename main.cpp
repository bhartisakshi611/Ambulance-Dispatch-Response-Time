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

int main() {
    Location base(0.0, 0.0);
    Location call(3.0, 4.0);

    cout << "Base se call location ki distance: " << base.distanceTo(call) << endl;

    try {
        throw NoAmbulanceException("Test exception: Koi free ambulance nahi mili.");
    } catch (const NoAmbulanceException& ex) {
        cout << "Exception caught -> " << ex.getMessage() << endl;
    }

    return 0;
}