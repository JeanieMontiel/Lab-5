#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
 
//  Fraction class — same as previous lab with two additions:
//  1. static objectCount to track how many Fraction objects are in memory
//  2. operator* to multiply two fractions
//  ___________
class Fraction
{
private:
    int numerator;
    int denominator;
 
    // To counts how many are currently in memory
    static int objectCount;
 
public:
    // Constructor 
    Fraction()
    {
        numerator   = 0;
        denominator = 1;
        objectCount++;
    }
 
    // Destructor
    ~Fraction()
    {
        objectCount--;
    }
 
    // Accessors
    int GetNumerator()   const { return numerator;   }
    int GetDenominator() const { return denominator; }
 
    // Mutators for error checking
    void SetNumerator(int num)  { SetFraction(num, denominator); }
    void SetDenominator(int den){ SetFraction(numerator, den);   }
 
    // To resets to 0/1 if values are invalid
    void SetFraction(int num, int den)
    {
        if (num < 0 || den <= 0)
        {
            numerator   = 0;
            denominator = 1;
        }
        else
        {
            numerator   = num;
            denominator = den;
        }
    }
 
    // Returns fraction as a string to skip whole part if 0
    string ToString() const
    {
        int whole     = numerator / denominator;
        int remainder = numerator % denominator;
 
        if (remainder == 0)
            return to_string(whole);
 
        if (whole == 0)
            return to_string(remainder) + "/" + to_string(denominator);
 
        return to_string(whole) + " " + to_string(remainder) + "/" + to_string(denominator);
    }
 
    // Prints the fraction by calling ToString()
    void PrintFraction() const { cout << ToString() << endl; }
 
    // Returns how many Fraction objects are currently alive in memory
    static int GetObjectCount() { return objectCount; }
 
    // Multiplies two fractions: (a/b) * (c/d) = (a*c)/(b*d)
    const Fraction operator*(const Fraction& other) const
    {
        Fraction result;
        result.SetFraction(numerator * other.numerator, denominator * other.denominator);
        return result;
    }
};
 
// Static member must be initialized outside the class
int Fraction::objectCount = 0;
 
 
// Builds a dynamic array of fractions from 0/den to (den-1)/den
Fraction* buildFractions(int den)
{
    Fraction* fracs = new Fraction[den];
    for (int i = 0; i < den; i++)
        fracs[i].SetFraction(i, den);
    return fracs;
}
 
// Dynamic flat 2D table of products (row * den + col indexing)
Fraction* buildTable(Fraction* fracs, int den)
{
    Fraction* table = new Fraction[den * den];
    for (int row = 0; row < den; row++)
        for (int col = 0; col < den; col++)
            table[row * den + col] = fracs[row] * fracs[col];
    return table;
}
 
// Prints the multiplication table with right-aligned columns
void printTable(Fraction* fracs, Fraction* table, int den)
{
    int w = 8;
 
    // Print column headers [0] [1] [2] ...
    cout << setw(w) << " ";
    for (int col = 0; col < den; col++)
        cout << setw(w) << "[" + to_string(col) + "]";
    cout << "\n";
 
    // Print each row as... col 0 shows the row fraction, rest show products...
    for (int row = 0; row < den; row++)
    {
        cout << setw(w) << "[" + to_string(row) + "]";
 
        for (int col = 0; col < den; col++)
        {
            if (row == 0 && col == 0)
                cout << setw(w) << " ";                          // top-left cell is blank
            else if (row == 0)
                cout << setw(w) << fracs[col].ToString();        // header row shows fractions
            else if (col == 0)
                cout << setw(w) << fracs[row].ToString();        // first col shows row fraction
            else
                cout << setw(w) << table[row * den + col].ToString(); // inner cells are products
        }
        cout << "\n";
    }
}
 
// To free both dynamic arrays and print
object count before and after
void cleanup(Fraction*& fracs, Fraction*& table)
{
    cout << "\nObjects in memory before cleanup: " << Fraction::GetObjectCount() << "\n";
    delete[] table;  table = nullptr;
    delete[] fracs;  fracs = nullptr;
    cout << "Objects in memory after cleanup : " << Fraction::GetObjectCount() << "\n";
}
 
int main()
{
    char again = 'y';
 
    while (again == 'y' || again == 'Y')
    {
        int den;
        cout << "\nEnter denominator (must be > 0): ";
        cin >> den;
 
        if (den <= 0)
        {
            cout << "Invalid input. Denominator must be positive.\n";
        }
        else
        {
            Fraction* fracs = buildFractions(den);
            Fraction* table = buildTable(fracs, den);
 
            cout << "\nObjects currently in memory: " << Fraction::GetObjectCount() << "\n\n";
 
            printTable(fracs, table, den);
            cleanup(fracs, table);
        }
 
        cout << "\nRun again? (y/n): ";
        cin >> again;
    }
 
    cout << "Goodbye!\n";
    return 0;
}