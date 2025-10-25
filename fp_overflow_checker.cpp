#include <iostream>
#include <bitset>
#include <cstring>
#include <cmath>
#include <iomanip>

using namespace std;

// Convert float to IEEE 754 bit representation
void printIEEE754(float value) {
    unsigned int bits;
    memcpy(&bits, &value, sizeof(float));

    bitset<32> binary(bits);

    // Extract sign, exponent, and mantissa
    cout << binary[31] << " ";
    for (int i = 30; i >= 23; i--) {
        cout << binary[i];
    }
    cout << " ";
    for (int i = 22; i >= 0; i--) {
        cout << binary[i];
    }
}

// Get the overflow threshold
float getOverflowThreshold(float increment) {
    // The threshold is the smallest value where ULP (gap between representable numbers) >= increment
    // For a float with exponent E, ULP = 2^(E-23)
    // We need the smallest value where 2^(E-23) >= increment
    // This means we need E such that 2^E >= increment * 2^23

    // The threshold value is increment * 2^24 (the point where ULP equals increment)
    float threshold = increment * (1 << 24); // 2^24 = 16777216

    return threshold;
}

// Check if overflow will occur
bool willOverflow(float loop_bound, float increment) {
    float threshold = getOverflowThreshold(increment);
    return threshold <= loop_bound;
}

int main(int argc, char* argv[]) {
    // Check command-line arguments
    if (argc != 3) {
        cout << "usage:" << endl;
        cout << "        ./fp_overflow_checker loop_bound loop_counter" << endl;
        cout << endl;
        cout << "        loop_bound is a positive floating-point value" << endl;
        cout << "        loop_counter is a positive floating-point value" << endl;
        return 1;
    }

    // Parse arguments
    float loop_bound = atof(argv[1]);
    float loop_counter = atof(argv[2]);

    // Print IEEE representations
    cout << "Loop bound:   ";
    printIEEE754(loop_bound);
    cout << endl;

    cout << "Loop counter: ";
    printIEEE754(loop_counter);
    cout << endl;
    cout << endl;

    // Check for overflow
    if (willOverflow(loop_bound, loop_counter)) {
        cout << "Warning: Possible overflow!" << endl;
        cout << "Overflow threshold:" << endl;

        float threshold = getOverflowThreshold(loop_counter);
        cout << "    " << scientific << threshold << endl;
        cout << "    ";
        printIEEE754(threshold);
        cout << endl;
    } else {
        cout << "There is no overflow!" << endl;
    }

    return 0;
}
