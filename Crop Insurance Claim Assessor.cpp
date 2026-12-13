
#include <iostream>
#include <string>
using namespace std;

class Claim {
protected:
    string crop;
    float area, loss;
    const float minimumLoss;

public:
    Claim(string c, float a, float l)
        : crop(c), area(a), loss(l), minimumLoss(20.0) {}

    virtual float payout() = 0;

    virtual void assess() {
        cout << "\nCrop Name: " << crop;
        cout << "\nAffected Area: " << area << " hectares";
        cout << "\nLoss Percentage: " << loss << "%";

        if (loss < minimumLoss) {
            cout << "\nClaim Rejected!";
            cout << "\nReason: Loss is below 20%.\n";
        }
        else {
            cout << "\nClaim Approved!";
            cout << "\nInsurance Payout: Rs. " << payout() << endl;
        }
    }

    virtual ~Claim() {}
};

class DroughtClaim : public Claim {
public:
    DroughtClaim(string c, float a, float l)
        : Claim(c, a, l) {}

    float payout() override {
        return area * 5000 * loss / 100;
    }
};

class FloodClaim : public Claim {
public:
    FloodClaim(string c, float a, float l)
        : Claim(c, a, l) {}

    float payout() override {
        return area * 8000 * loss / 100;
    }
};

class PestClaim : public Claim {
public:
    PestClaim(string c, float a, float l)
        : Claim(c, a, l) {}

    float payout() override {
        return area * 4000 * loss / 100;
    }
};

int main() {
    Claim* claims[100];
    int n, choice;

    string crop;
    float area, loss;

    cout << "====================================\n";
    cout << "   CROP INSURANCE CLAIM ASSESSOR\n";
    cout << "====================================\n";

    cout << "\nEnter number of claims: ";
    cin >> n;

    if (n < 1 || n > 100) {
        cout << "Invalid number of claims!";
        return 0;
    }

    for (int i = 0; i < n; i++) {

        cout << "\n---------- CLAIM " << i + 1 << " ----------\n";

        cout << "Enter Crop Name: ";
        cin >> ws;
        getline(cin, crop);

        cout << "Enter Affected Area (hectares): ";
        cin >> area;

        cout << "Enter Loss Percentage: ";
        cin >> loss;

        if (area <= 0 || loss < 0 || loss > 100) {
            cout << "Invalid claim details! Please enter again.\n";
            return 0;
        }

        cout << "\nSelect Claim Type:\n";
        cout << "1. Drought Claim\n";
        cout << "2. Flood Claim\n";
        cout << "3. Pest Claim\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                claims[i] = new DroughtClaim(crop, area, loss);
                break;

            case 2:
                claims[i] = new FloodClaim(crop, area, loss);
                break;

            case 3:
                claims[i] = new PestClaim(crop, area, loss);
                break;

            default:
                cout << "Invalid Claim Type!";
                return 0;
        }
    }

    cout << "\n\n====================================\n";
    cout << "       CLAIM ASSESSMENT REPORT\n";
    cout << "====================================\n";

    for (int i = 0; i < n; i++) {
        cout << "\nClaim Number: " << i + 1 << endl;
        claims[i]->assess();
    }

    for (int i = 0; i < n; i++) {
        delete claims[i];
    }

    cout << "\n====================================\n";
    cout << "       ASSESSMENT COMPLETED\n";
    cout << "====================================\n";

    return 0;
}
