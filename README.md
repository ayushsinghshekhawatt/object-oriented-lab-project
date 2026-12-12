# Used Car Valuation Estimator

A small C++ console app that estimates and ranks the resale values of sample used cars.

## Features

- Stores each car's model, age, distance driven, condition rating, and original price in a `Car` object.
- Uses a `Valuation` structure to hold the estimated value and rank.
- Applies a constant annual depreciation rate of 12% and distance depreciation of 2% per 10,000 km.
- Adjusts the estimate by 5% for each condition-rating point above or below the neutral rating of 3 (ratings use a 1–5 scale).
- Ranks cars from highest to lowest estimate and prints an aligned valuation table.
- Demonstrates templated `average` and `maximum` functions with both `double` and `int` arrays.

## Valuation formula

For original price `P`, age `y` in years, distance `d` in kilometres, and condition rating `c`:

```text
estimate = P × (1 − 0.12)^y × (1 − 0.02)^(d / 10,000) × (1 + 0.05 × (c − 3))
```

The result is clamped to zero or higher. Distance depreciation is applied proportionally for partial 10,000 km intervals.

## Build and run

Requires a C++17 compatible compiler.

```sh
c++ -std=c++17 -Wall -Wextra -pedantic used_car_valuation.cpp -o used_car_valuation
./used_car_valuation
```

On Windows with MinGW, run the generated executable as `used_car_valuation.exe`.

## Customize the sample cars

Edit the `cars` array in `main()`. Each `Car` constructor takes these values in order:

```text
model, age in years, distance in km, condition rating (1–5), original price in INR
```

The depreciation rates are class constants on `Car`.
