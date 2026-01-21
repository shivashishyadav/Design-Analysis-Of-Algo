/**
 * @file R_No_58_P1_ShivashishYadav.cpp
 * @brief Empirical analysis of Insertion Sort algorithm on Person records.
 * * This program reads multiple CSV datasets, performs Insertion Sort based on 
 * different criteria (Age, Name, and Name-Age combination), and logs the 
 * average number of comparisons and assignments to result files.
 * * @author Shivashish Yadav
 * @date 2026-01-19
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <string>
#include <direct.h>   // For _mkdir (GCC 6.3/Windows compatible)

using namespace std;

/**
 * @struct Person
 * @brief Represents an individual with a name and age.
 */
struct Person {
    string name;  /**< Name of the person */
    double age;   /**< Age of the person (represented as double for precision) */
};

// ---------------- CSV READER ----------------

/**
 * @brief Reads person records from a CSV file.
 * * @param file Path to the source CSV file.
 * @return vector<Person> A collection of Person objects.
 */
vector<Person> readCSV(const string &file) {
    vector<Person> data;
    ifstream fin(file);
    string line;

    getline(fin, line); // Skip the header row (name,age)

    while (getline(fin, line)) {
        stringstream ss(line);
        string name, age;
        getline(ss, name, ','); // Extract name
        getline(ss, age, ',');  // Extract age string
        data.push_back({name, stod(age)}); // Convert age to double and store
    }
    return data;
}

// ---------------- CSV WRITER ----------------

/**
 * @brief Writes a vector of Person objects to a CSV file.
 * * @param file Target file path.
 * @param data Reference to the vector of Person objects.
 */
void writeCSV(const string &file, vector<Person> &data) {
    ofstream fout(file);
    fout << "name,age\n"; // Write header
    for (auto &p : data)
        fout << p.name << "," << p.age << "\n";
}

// ---------------- INSERTION SORT BY AGE ----------------

/**
 * @brief Sorts Person objects by age using Insertion Sort.
 * * 
 * * @param a Vector to be sorted.
 * @param comp Counter for comparison operations.
 * @param assign Counter for assignment operations.
 */
void sortByAge(vector<Person> &a, long long &comp, long long &assign) {
    for (int i = 1; i < a.size(); i++) {
        Person key = a[i]; 
        assign++; // Moving element to key

        int j = i - 1;
        /* Move elements of a[0..i-1] that are greater than key.age
           to one position ahead of their current position */
        while (j >= 0) {
            comp++; // Comparison inside while condition
            if (a[j].age > key.age) {
                a[j + 1] = a[j];
                assign++;
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
        assign++; // Final placement of key
    }
}

// ---------------- INSERTION SORT BY NAME ----------------

/**
 * @brief Sorts Person objects alphabetically by name using Insertion Sort.
 * * @param a Vector to be sorted.
 * @param comp Counter for comparison operations.
 * @param assign Counter for assignment operations.
 */
void sortByName(vector<Person> &a, long long &comp, long long &assign) {
    for (int i = 1; i < a.size(); i++) {
        Person key = a[i];
        assign++;

        int j = i - 1;
        while (j >= 0) {
            comp++;
            if (a[j].name > key.name) {
                a[j + 1] = a[j];
                assign++;
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
        assign++;
    }
}

// ---------------- INSERTION SORT BY NAME THEN AGE ----------------

/**
 * @brief Sorts Person objects by Name (primary) and Age (secondary).
 * * This implements a stable tie-breaking logic: if names are identical, 
 * the older person is placed later.
 * * @param a Vector to be sorted.
 * @param comp Counter for comparison operations.
 * @param assign Counter for assignment operations.
 */
void sortByNameThenAge(vector<Person> &a, long long &comp, long long &assign) {
    for (int i = 1; i < a.size(); i++) {
        Person key = a[i];
        assign++;

        int j = i - 1;
        while (j >= 0) {
            comp++;
            // Check primary key (name), then secondary key (age) if names match
            if (a[j].name > key.name ||
               (a[j].name == key.name && a[j].age > key.age)) {
                a[j + 1] = a[j];
                assign++;
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
        assign++;
    }
}

// ---------------- MAIN ----------------

/**
 * @brief Entry point of the program.
 * * Coordinates the reading of datasets from 10 to 100 elements, 
 * performs three types of sorts, and outputs statistical averages.
 */
int main() {
    string ROLL = "R_No_58_P1_ShivashishYadav";

    // Setup: Create result directory structure
    _mkdir("../results");
    _mkdir("../results/sort_by_name");
    _mkdir("../results/sort_by_age");
    _mkdir("../results/sort_by_namethenage");

    // Initialize average result files
    ofstream avgName("../results/" + ROLL + "_avg_name.csv");
    ofstream avgAge("../results/" + ROLL + "_avg_age.csv");
    ofstream avgNTA("../results/" + ROLL + "_avg_namethenage.csv");

    avgName << "n,avg_comparisons,avg_assignments\n";
    avgAge  << "n,avg_comparisons,avg_assignments\n";
    avgNTA  << "n,avg_comparisons,avg_assignments\n";

    // Outer loop: Iterate through dataset sizes (n=10, 20, ..., 100)
    for (int n = 10; n <= 100; n += 10) {
        long long tcN = 0, taN = 0; // Totals for Name sort
        long long tcA = 0, taA = 0; // Totals for Age sort
        long long tcNA = 0, taNA = 0; // Totals for Name-Then-Age sort

        // Inner loop: Process 10 different instances for each size n
        for (int i = 1; i <= 10; i++) {
            string base =
                "../datasets/" + ROLL +
                "_dataset_n" + to_string(n) +
                "_instance_" + to_string(i) + ".csv";

            vector<Person> d;
            long long c, a;

            // ---- Task 1: Sort by Name ----
            d = readCSV(base);
            c = a = 0;
            sortByName(d, c, a);
            writeCSV("../results/sort_by_name/" + ROLL + "_sorted_n" + to_string(n) + "_i" + to_string(i) + ".csv", d);
            tcN += c; taN += a;

            // ---- Task 2: Sort by Age ----
            d = readCSV(base);
            c = a = 0;
            sortByAge(d, c, a);
            writeCSV("../results/sort_by_age/" + ROLL + "_sorted_n" + to_string(n) + "_i" + to_string(i) + ".csv", d);
            tcA += c; taA += a;

            // ---- Task 3: Sort by Name then Age ----
            d = readCSV(base);
            c = a = 0;
            sortByNameThenAge(d, c, a);
            writeCSV("../results/sort_by_namethenage/" + ROLL + "_sorted_n" + to_string(n) + "_i" + to_string(i) + ".csv", d);
            tcNA += c; taNA += a;
        }

        // Calculate and write the averages for the current n to the summary CSVs
        avgName << n << "," << tcN / 10.0 << "," << taN / 10.0 << "\n";
        avgAge  << n << "," << tcA / 10.0 << "," << taA / 10.0 << "\n";
        avgNTA  << n << "," << tcNA / 10.0 << "," << taNA / 10.0 << "\n";
    }

    return 0;
}