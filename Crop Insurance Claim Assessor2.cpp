
#include <iostream>
#include <string>
using namespace std;

class Claim {
protected:
    string crop;
    float area;
    float loss;

    const float minimumLoss;

public:
    Claim(string c, float a, float l)
        : crop(c), area(a), loss(l), minimumLoss(20.0) {}

    virtual float payout() {
        return 0;
    }

    virtual void assess() {
        if (loss < minimumLoss) {
            cout << "Claim Rejected: Loss below minimum limit.\n";
        }
        else {
            cout << "Approved Payout: Rs. " << payout() << endl;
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
    Claim* claims[3];

    claims[0] = new DroughtClaim("Wheat", 2, 60);
    claims[1] = new FloodClaim("Rice", 3, 75);
    claims[2] = new PestClaim("Cotton", 1.5, 10);

    cout << "=================================\n";
    cout << "   CROP INSURANCE CLAIM ASSESSOR\n";
    cout << "=================================\n";

    for (int i = 0; i < 3; i++) {
        cout << "\nClaim " << i + 1 << endl;
        claims[i]->assess();
    }

    for (int i = 0; i < 3; i++) {
        delete claims[i];
    }

    return 0;
}
