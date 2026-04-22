/**
Author: Ell Roska
Date: 14 April, 2026
Description: Outline necessary functions and menus for a corner grocer to accurately track sold 
             produce in both integer and histogram formats while creating a backup .dat file with an 
             accumulated dictionary with key-value pairs
*/
#include "CornerGrocer.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

/** 
Function to set keys in map to lower case so they are uniformed in casing for ease of search
responses
*/ 
string ToLower(const string& str) {
   string result = str;
   transform(result.begin(), result.end(), result.begin(), ::tolower);
   return result;
}
/**
Read input file stream and and increment the itemFrequency later used as a value for the dictionary
where the keys are the items being read from the input file
*/
void CornerGrocer::ReadTextInputFile(const string& filename) {
    ifstream inputFileStream(filename);
    if (!inputFileStream.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }
    
    string item;
    while (inputFileStream >> item) {
        item = ToLower(item);
        itemFrequency[item]++;
    }
    
    inputFileStream.close();
}

/**
Get item frequency of items in the input file from the previous function
*/
int CornerGrocer::GetItemFrequency(const string& item) const {
   if (itemFrequency.count(item)) {
      return itemFrequency.at(item);
   }
   return 0;
}

/**
Print items and their frequency with an integer value
*/
void CornerGrocer::PrintAllFrequencies() const {
   for (auto pair : itemFrequency) {
      cout << pair.first << " " << pair.second << endl;
   }
}

/**
Print items and their frequency as a histogram
*/
void CornerGrocer::PrintHistogram() const {
   for (auto pair : itemFrequency) {
      cout << pair.first << " ";

      for (int i = 0; i < pair.second; ++i) {
         cout << "$";
      }

      cout << endl;
   }
}

/**
Write the frequency.dat file as backup for the program of the key-values from the map
*/
void CornerGrocer::WriteDataFile(const string& oFilename) const {
   ofstream outFS(oFilename);

   for (auto pair : itemFrequency) {
      outFS << pair.first << " " << pair.second << endl;
   }

   outFS.close();
}

/**
Terminal menu with options to search for a specific item, print all items with int values, print histogram of items, exit the program and create the frequency.dat upon exit
*/
void CornerGrocer::DisplayMenu() const {
   cout << "\nMenu for items. Enter a number to execute the function you want. Exiting creates a backup file:\n";
   cout << "1. Search for item\n";
   cout << "2. Print all items\n";
   cout << "3. Print histogram\n";
   cout << "4. Exit\n";
   cout << "Enter choice: ";
}

/**
Run the menu using a do-while loop with input validation (I learned from the last time) that only 
accepts the integer values 1 - 4. Also, auto-generate the frequency.dat file the second the program 
is ran.
Previous iteration created the file on exit but I feel it should auto-generate the file the second the
program is ran.
*/
void CornerGrocer::RunMenu() const {
   int choice = 0;
   string item;

   do {
      DisplayMenu();
      WriteDataFile("frequency.dat");

      cin >> choice;

      if (cin.fail()) {
         cin.clear();
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
         cout << "Invalid choice. Please enter 1-4.\n";
         continue;
      }

      switch (choice) {
         case 1:
            cout << "Enter item: ";
            cin >> item;
            item = ToLower(item);
            cout << item << " appears "
                 << GetItemFrequency(ToLower(item)) << " times.\n";
            break;

         case 2:
            PrintAllFrequencies();
            break;

         case 3:
            PrintHistogram();
            break;

         case 4:
            cout << "Exiting program.\n";
            break;

         default:
            cout << "Invalid choice. Please enter 1-4.\n";
      }

   } while (choice != 4);
}