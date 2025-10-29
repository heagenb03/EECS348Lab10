// Heagen Bell
// Date 10/29/2025
// Lab: 10
// Description: Implement a calculator using strings only from the test file
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

int compareAbsolute(string num1, string num2) {
    /* Compare abs value of num1 and num2
    Args:
        num1 (string): first number as string
        num2 (string): second number as string
    Returns:
        int: 1 if num1 > num2, -1 if num1 < num2, 0 if equal
    */
    string int1, dec1, int2, dec2; // Declare integer and decimal parts
    
    size_t decimal_index1 = num1.find('.'); // Find decimal point in num1
    if (decimal_index1 != string::npos) { // If decimal point found
        int1 = num1.substr(0, decimal_index1); // Integer part
        dec1 = num1.substr(decimal_index1 + 1); // Decimal part
    } else { // No decimal point
        int1 = num1; // Whole number is integer part
        dec1 = ""; // No decimal part
    }
    
    size_t decimal_index2 = num2.find('.'); // Find decimal point in num2
    if (decimal_index2 != string::npos) { // If decimal point found
        int2 = num2.substr(0, decimal_index2); // Integer part
        dec2 = num2.substr(decimal_index2 + 1); // Decimal part
    } else { // No decimal point
        int2 = num2; // Whole number is integer part
        dec2 = ""; // No decimal part
    }

    if (dec1 == dec2) { // If decimal parts are equal
        return 0; // Numbers are equal
    }

    if (int1.length() > int2.length()) { // Compare lengths of integer parts
        return 1; // num1 is greater
    } else if (int1.length() < int2.length()) { // If int1 is shorter
        return -1; // num2 is greater
    }

    if (int1 > int2) { // Compare integer parts lexicographically
        return 1; // num1 is greater
    } else if (int1 < int2) { // If int1 is less
        return -1; // num2 is greater
    }
    
    while (dec1.length() < dec2.length()) { // Pad dec1 with zeros
        dec1 += "0"; // Make decimal parts same length
    }

    while (dec2.length() < dec1.length()) { // Pad dec2 with zeros
        dec2 += "0"; // Make decimal parts same length
    }
    
    if (dec1 > dec2) { // Compare decimal parts lexicographically
        return 1; // num1 is greater
    } else if (dec1 < dec2) { // If dec1 is less
        return -1; // num2 is greater
    }

    return 0; // Numbers are equal
}

string addPositiveNumbers(string num1, string num2) {
    /* Add two positive numbers represented as strings
    Args:
        num1 (string): first positive number as string
        num2 (string): second positive number as string
    Returns:
        string: sum of num1 and num2 as string
    */
    string int1, dec1, int2, dec2; // Declare integer and decimal parts

    size_t decimal_index1 = num1.find('.'); // Find decimal point in num1
    if (decimal_index1 != string::npos) { // If decimal point found
        int1 = num1.substr(0, decimal_index1); // Integer part
        dec1 = num1.substr(decimal_index1 + 1); // Decimal part
    } else { // No decimal point
        int1 = num1; // Whole number is integer part
        dec1 = ""; // No decimal part
    }

    size_t decimal_index2 = num2.find('.'); // Find decimal point in num2
    if (decimal_index2 != string::npos) { // If decimal point found
        int2 = num2.substr(0, decimal_index2); // Integer part
        dec2 = num2.substr(decimal_index2 + 1); // Decimal part
    } else { // No decimal point
        int2 = num2; // Whole number is integer part
        dec2 = ""; // No decimal part
    }

    while (dec1.length() < dec2.length()) { // Pad dec1 with zeros
        dec1 += "0"; // Make decimal parts same length
    }

    while (dec2.length() < dec1.length()) { // Pad dec2 with zeros
        dec2 += "0"; // Make decimal parts same length
    }

    string resultDecimal = ""; // Initialize result decimal part
    int carry = 0; // Initialize carry for addition
    for (int i = dec1.length() - 1; i >= 0; i--) { // Add decimal parts from right to left
        int d1 = dec1[i] - '0'; // Convert char to int
        int d2 = dec2[i] - '0'; // Convert char to int
        int sum = d1 + d2 + carry; // Add digits and carry
        carry = sum / 10; // Calculate new carry
        resultDecimal = char('0' + (sum % 10)) + resultDecimal; // Add digit to result
    }
    
    string resultInteger = ""; // Initialize result integer part
    int i = int1.length() - 1; // Index for int1
    int j = int2.length() - 1; // Index for int2
    while (i >= 0 || j >= 0 || carry > 0) { // Add integer parts from right to left
        int d1; // Digit from num1
        if (i >= 0) { // If digits remain in int1
            d1 = int1[i] - '0'; // Convert char to int
        } else { // No more digits in int1
            d1 = 0; // Use 0
        }

        int d2; // Digit from num2
        if (j >= 0) { // If digits remain in int2
            d2 = int2[j] - '0'; // Convert char to int
        } else { // No more digits in int2
            d2 = 0; // Use 0
        }
        int sum = d1 + d2 + carry; // Add digits and carry
        carry = sum / 10; // Calculate new carry
        resultInteger = char('0' + (sum % 10)) + resultInteger; // Add digit to result
        i--; // Move to next digit in int1
        j--; // Move to next digit in int2
    }
    
    if (resultDecimal.empty()) { // If no decimal part
        return resultInteger; // Return integer only
    } else { // Has decimal part
        return resultInteger + "." + resultDecimal; // Return complete result
    }
}

string subtractPositiveNumbers(string num1, string num2) {
    /* Subtract two positive numbers (num1 - num2) represented as strings
    Args:
        num1 (string): first positive number as string
        num2 (string): second positive number as string
    Returns:
        string: difference of num1 and num2 as string
    */
    string int1, dec1, int2, dec2; // Declare integer and decimal parts
    
    size_t decimal_index1 = num1.find('.'); // Find decimal point in num1
    if (decimal_index1 != string::npos) { // If decimal point found
        int1 = num1.substr(0, decimal_index1); // Integer part
        dec1 = num1.substr(decimal_index1 + 1); // Decimal part
    } else { // No decimal point
        int1 = num1; // Whole number is integer part
        dec1 = ""; // No decimal part
    }
    
    size_t decimal_index2 = num2.find('.'); // Find decimal point in num2
    if (decimal_index2 != string::npos) { // If decimal point found
        int2 = num2.substr(0, decimal_index2); // Integer part
        dec2 = num2.substr(decimal_index2 + 1); // Decimal part
    } else { // No decimal point
        int2 = num2; // Whole number is integer part
        dec2 = ""; // No decimal part
    }
    
    while (dec1.length() < dec2.length()) { // Pad dec1 with zeros
        dec1 += "0"; // Make decimal parts same length
    }

    while (dec2.length() < dec1.length()) { // Pad dec2 with zeros
        dec2 += "0"; // Make decimal parts same length
    }
    
    string resultDec = ""; // Initialize result decimal part
    int borrow = 0; // To track borrow for subtraction
    for (int i = dec1.length() - 1; i >= 0; i--) { // Subtract decimal parts from right to left
        int d1 = dec1[i] - '0'; // Convert char to int
        int d2 = dec2[i] - '0'; // Convert char to int
        int diff = d1 - d2 - borrow; // Subtract digits and borrow
        if (diff < 0) { // If result is negative
            diff += 10; // Borrow from next digit
            borrow = 1; // Borrow is set
        } else { // Result is non-negative
            borrow = 0; // No borrow
        }
        resultDec = char('0' + diff) + resultDec; // Add digit to result
    }
    
    // Subtract integer parts
    string resultInt = ""; // Initialize result integer part
    int i = int1.length() - 1; // Index for int1
    int j = int2.length() - 1; // Index for int2
    while (i >= 0 || j >= 0) { // Subtract integer parts from right to left
        int d1; // Digit from num1
        if (i >= 0) { // If digits remain in int1
            d1 = int1[i] - '0'; // Convert char to int
        } else { // No more digits in int1
            d1 = 0; // Use 0
        }

        int d2; // Digit from num2
        if (j >= 0) { // If digits remain in int2
            d2 = int2[j] - '0'; // Convert char to int
        } else { // No more digits in int2
            d2 = 0; // Use 0
        }

        int diff = d1 - d2 - borrow; // Subtract digits and borrow
        if (diff < 0) { // If result is negative
            diff += 10; // Borrow from next digit
            borrow = 1; // Borrow is set
        } else { // Result is non-negative
            borrow = 0; // No borrow
        }
        resultInt = char('0' + diff) + resultInt; // Add digit to result
        i--; // Move to next digit in int1
        j--; // Move to next digit in int2
    }

    if (resultDec.empty()) { // If no decimal part
        return resultInt; // Return integer only
    } else { // Has decimal part
        return resultInt + "." + resultDec; // Return complete result
    }
}

string addNumbers(string num1, string num2) {
    /* Add two numbers (positive or negative) represented as strings
    Args:
        num1 (string): first number as string (can be positive or negative)
        num2 (string): second number as string (can be positive or negative)
    Returns:
        string: sum of num1 and num2 as string
    */
    bool neg1 = false; // if num1 is negative, def is false
    bool neg2 = false; // if num2 is negative, def is false

    if (num1[0] == '-') { // If num1 is negative
        neg1 = true; // Set negative to true
        num1 = num1.substr(1); // Remove negative sign
    } else if (num1[0] == '+') { // If num1 has explicit positive sign
        num1 = num1.substr(1); // Remove positive sign
    }

    if (num2[0] == '-') { // If num2 is negative
        neg2 = true; // Set negative to true
        num2 = num2.substr(1); // Remove negative sign
    } else if (num2[0] == '+') { // If num2 has explicit positive sign
        num2 = num2.substr(1); // Remove positive sign
    }
    
    string result; // Variable to store result

    if (neg1 == false && neg2 == false) { // Both numbers are positive
        result = addPositiveNumbers(num1, num2); // Add them
    } else if (neg1 == true && neg2 == true) { // Both numbers are negative
        result = "-" + addPositiveNumbers(num1, num2); // Add magnitudes and negate
    } else { // One positive and one negative
        int cmp = compareAbsolute(num1, num2); // Compare absolute values
        if (cmp == 0) { // If equal magnitude
            result = "0"; // Result is zero
        } else if (cmp > 0) { // If num1 has larger magnitude
            result = subtractPositiveNumbers(num1, num2); // Subtract smaller from larger
            if (neg1) result = "-" + result; // Apply sign of larger
        } else { // If num2 has larger magnitude
            result = subtractPositiveNumbers(num2, num1); // Subtract smaller from larger
            if (neg2) result = "-" + result; // Apply sign of larger
        }
    }
    return result; // Return final result
}

int main() {
    /* Main function to read numbers from file and add them
    */
    string filename; // Variable to store filename
    cout << "Enter the filename: "; // Prompt user for filename
    cin >> filename; // Read filename from user

    ifstream inputFile(filename); // Open file for reading
    if (!inputFile) { // If file cannot be opened
        cerr << "Error opening file." << endl; // Print error message
        return 1; // Exit with error code
    }

    string line; // Variable to store each line
    while (getline(inputFile, line)) { // Read file line by line
        string num1 = ""; // Initialize first number
        string num2 = ""; // Initialize second number
        
        int i = 0; // Index for line
        int length = line.length(); // Get line length
        while (i < length && (line[i] == ' ' || line[i] == '\t')) { // Skip leading whitespace
            i++; // Move to next character
        }
        
        while (i < length && line[i] != ' ' && line[i] != '\t') { // Read first number
            num1 += line[i]; // Append character to num1
            i++; // Move to next character
        }
        
        while (i < length && (line[i] == ' ' || line[i] == '\t')) { // Skip whitespace between numbers
            i++; // Move to next character
        }
        
        while (i < length && line[i] != ' ' && line[i] != '\t' && line[i] != '\n' && line[i] != '\r') { // Read second number
            num2 += line[i]; // Append character to num2
            i++; // Move to next character
        }
        
        if (num1.empty() || num2.empty()) { // If either number is empty
            cout << "Invalid line" << endl; // Print error message
            continue; // Skip to next line
        }

        string result = addNumbers(num1, num2); // Add the two numbers
        cout << result << endl; // Print result
    }

    inputFile.close(); // Close the file
    return 0; // Exit successfully
}