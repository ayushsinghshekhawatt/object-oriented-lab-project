#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>

using namespace std;

struct Valuation {
    double estimatedValue{};
    int rank{};
};

class Car {
public:
    Car(string model, int ageYears, double distanceKm, int conditionRating,
        double originalPrice)
        : model_(move(model)),
          ageYears_(ageYears),
          distanceKm_(distanceKm),
          conditionRating_(conditionRating),
          originalPrice_(originalPrice) {}

    Valuation estimate() const {
        // Each year and each 10,000 km apply a separate depreciation factor.
        const double ageFactor = max(0.0, 1.0 - kAnnualDepreciationRate);
        const double distanceFactor = max(0.0, 1.0 - kDistanceDepreciationRate);

        double value = originalPrice_ * pow(ageFactor, ageYears_)
                     * pow(distanceFactor, distanceKm_ / 10000.0);

        // Rating is on a 1–5 scale: each point from neutral (3) moves value by 5%.
        const double conditionMultiplier =
            1.0 + (conditionRating_ - 3) * 0.05;
        value *= conditionMultiplier;

        return {max(0.0, value), 0};
    }

    const string& model() const { return model_; }
    int ageYears() const { return ageYears_; }
    double distanceKm() const { return distanceKm_; }
    int conditionRating() const { return conditionRating_; }

    static constexpr double kAnnualDepreciationRate = 0.12;
    static constexpr double kDistanceDepreciationRate = 0.02;

private:
    string model_;
    int ageYears_;
    double distanceKm_;
    int conditionRating_;
    double originalPrice_;
};

template <typename T>
double average(const T values[], size_t count) {
    if (count == 0) return 0.0;

    double total = 0.0;
    for (size_t i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

template <typename T>
T maximum(const T values[], size_t count) {
    if (count == 0) return T{};

    T result = values[0];
    for (size_t i = 1; i < count; ++i) {
        if (values[i] > result) {
            result = values[i];
        }
    }
    return result;
}

int main() {
    constexpr size_t carCount = 5;

    Car cars[carCount] = {
        {"", 0, 0, 0, 0},
        {"", 0, 0, 0, 0},
        {"", 0, 0, 0, 0},
        {"", 0, 0, 0, 0},
        {"", 0, 0, 0, 0}
    };

    // Get details for each car from the user.
    for (size_t i = 0; i < carCount; ++i) {
        string model;
        int ageYears;
        double distanceKm;
        int conditionRating;
        double originalPrice;

        cout << "\nEnter details for car " << i + 1 << ":\n";

        cout << "Model: ";
        getline(cin >> ws, model);

        cout << "Age in years: ";
        cin >> ageYears;

        cout << "Distance in km: ";
        cin >> distanceKm;

        cout << "Condition rating (1-5): ";
        cin >> conditionRating;

        cout << "Original price (INR): ";
        cin >> originalPrice;

        cars[i] = Car(model, ageYears, distanceKm, conditionRating, originalPrice);
    }

    Valuation valuations[carCount];
    double values[carCount];
    int ages[carCount];

    for (size_t i = 0; i < carCount; ++i) {
        valuations[i] = cars[i].estimate();
        values[i] = valuations[i].estimatedValue;
        ages[i] = cars[i].ageYears();
    }

    // Assign ranks in descending order; ties share the same rank.
    for (size_t i = 0; i < carCount; ++i) {
        int rank = 1;
        for (size_t j = 0; j < carCount; ++j) {
            if (values[j] > values[i]) {
                ++rank;
            }
        }
        valuations[i].rank = rank;
    }

    cout << "\nUSED CAR VALUATION ESTIMATOR\n"
         << "Annual depreciation: "
         << Car::kAnnualDepreciationRate * 100
         << "% | Distance depreciation: "
         << Car::kDistanceDepreciationRate * 100
         << "% per 10,000 km\n\n";

    cout << left << setw(5) << "Rank"
         << setw(20) << "Model"
         << right << setw(7) << "Age"
         << setw(15) << "Distance (km)"
         << setw(11) << "Condition"
         << setw(18) << "Estimate (INR)" << '\n';

    cout << string(76, '-') << '\n';

    for (size_t i = 0; i < carCount; ++i) {
        cout << left << setw(5) << valuations[i].rank
             << setw(20) << cars[i].model()
             << right << setw(7) << cars[i].ageYears()
             << setw(15) << fixed << setprecision(0) << cars[i].distanceKm()
             << setw(11) << (to_string(cars[i].conditionRating()) + "/5")
             << setw(18) << setprecision(2) << valuations[i].estimatedValue
             << '\n';
    }

    cout << "\nAverage estimated value: INR "
         << fixed << setprecision(2) << average(values, carCount)
         << '\n'
         << "Maximum age: " << maximum(ages, carCount) << " years\n"
         << "Maximum estimate: INR " << maximum(values, carCount)
         << '\n';

    return 0;
}