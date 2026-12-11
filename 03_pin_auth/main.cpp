#include <iostream>
using namespace std;

int main() {
    constexpr int pin{4826};
    int remainingAttempts{3};
    int enteredPin{0};

    // Loop until the user runs out of valid attempts
    while (remainingAttempts > 0) {
        cout << "Enter the PIN (4 digits): ";
        cin >> enteredPin;

        // Check if the PIN is out of range (does not consume an attempt)
        if (enteredPin < 1000 || enteredPin > 9999) {
            cout << "Invalid input. The PIN must contain 4 digits." << endl;
        }
        // Check if the entered PIN matches the secret PIN
        else if (enteredPin == pin) {
            cout << "Access granted." << endl;
            break; // Exit the loop immediately on success
        } 
        // Valid but incorrect PIN
        else {
            remainingAttempts--;
            cout << "Incorrect PIN. " << remainingAttempts << " attempts remaining." << endl;
        }
    }

    // Display lock message if all attempts were used
    if (remainingAttempts == 0) {
        cout << "Too many incorrect attempts. Access locked." << endl;
    }

    return 0;
}

/* 
 * Explanation 1:
 * The loop can be terminated by two conditions: first, when the user enters the correct PIN, 
 * which immediately triggers a break statement to exit the loop with success; second, when 
 * the user exhausts all three valid attempts (meaning remainingAttempts reaches zero), 
 * causing the while condition to become false and locking the access.
 *
 * Explanation 2:
 * The attempt counter must be updated only when a valid four-digit PIN is entered but turns 
 * out to be incorrect (inside the final else block). Moving this update outside the condition 
 * or placing it before the range check would create a logical error, because invalid inputs 
 * (such as numbers outside 1000–9999) would incorrectly consume one of the attempts.
 */

 
/*
 * Test 1:
 * input: 4826
 * output: Access granted.
 *
 * Test 2:
 * input: 999, 4826
 * output: Invalid input. The PIN must contain 4 digits.
 *         Access granted.
 *
 * Test 3:
 * input: 1234, 2345, 3456
 * output: Incorrect PIN. 2 attempts remaining.
 *         Incorrect PIN. 1 attempt remaining.
 *         Incorrect PIN. 0 attempts remaining.
 *         Too many incorrect attempts. Access locked.
 *
 * Test 4:
 * input: 1000
 * output: Incorrect PIN. 2 attempts remaining.
 *
 * Test 5:
 * input: 9999
 * output: Incorrect PIN. 2 attempts remaining.
 *
 * Test 6:
 * input: 10000
 * output: Invalid input. The PIN must contain 4 digits.
 */