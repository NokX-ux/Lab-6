// Nouredine Selka
// CIS-162
// Lab 6: Binary to Decimal Conversion

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Function prototypes
void printHeader();
void processFile(ifstream &inFile);
void printResult(string binary, int decimal, bool isBad);

int main()
{
    // Precondition: The file "BinaryIn.dat" exists and contains binary numbers.
    // Postcondition: The binary numbers and their decimal equivalents are printed to the screen.

    ifstream inFile("BinaryIn.dat");

    if (!inFile)
    {
        cout << "Error: Could not open BinaryIn.dat" << endl;
        return 1;
    }

    // Main() is short. It just calls the functions to do the work!
    printHeader();
    processFile(inFile);
    inFile.close();

    return 0;
}

// Function: printHeader
// Purpose: Prints the column headings
void printHeader()
{
    cout << "Binary Number\tDecimal Equivalent" << endl;
    cout << "-----------------------------------" << endl;
}

// Function: processFile
// Purpose: Reads the file character by character and calculates the decimal
void processFile(ifstream &inFile)
{
    char c;
    string binaryNum = "";
    int decimalNum = 0;
    bool isBad = false;

    // Read one character at a time
    while (inFile.get(c))
    {
        if (c == '\n')
        {
            if (binaryNum != "")
            {
                printResult(binaryNum, decimalNum, isBad);
            }
            // Reset everything for the next number
            binaryNum = "";
            decimalNum = 0;
            isBad = false;
        }
        else if (c == ' ')
        {
            // If a space appears after a digit has started, it is a bad digit
            if (binaryNum != "")
            {
                isBad = true;
            }
            binaryNum += c;
        }
        else if (c == '0' || c == '1')
        {
            binaryNum += c;
            // The math to convert binary to decimal
            decimalNum = (decimalNum * 2) + (c - '0');
        }
        else
        {
            // If it's not 0, 1, space, or newline, it's bad input
            isBad = true;
            binaryNum += c;
        }
    }

    // Print the very last line if the file doesn't end with a newline
    if (binaryNum != "")
    {
        printResult(binaryNum, decimalNum, isBad);
    }
}

// Function: printResult
// Purpose: Outputs a single line of results to keep the code clean
void printResult(string binary, int decimal, bool isBad)
{
    if (isBad)
    {
        cout << binary << "\tBad digit on input" << endl;
    }
    else
    {
        cout << binary << "\t" << decimal << endl;
    }
}