/**
Author: Ell Roska
Date: 14 April, 2026
Description: Outline necessary functions and menus for a corner grocer to accurately track sold 
             produce in both integer and histogram formats while creating a backup .dat file with an 
             accumulated dictionary with key-value pairs
*/
#ifndef CORNERGROCER_H
#define CORNERGROCER_H
#include <string>
#include <map>
using namespace std;

class CornerGrocer {
    public:
        // Main functionality of Reading the input file then outputting a data file as backup
        void ReadTextInputFile(const string& filename);
        void WriteDataFile(const string& oFilename) const;
        
        // Functions used by the menu options
        int GetItemFrequency (const string& item) const;
        void PrintAllFrequencies() const;
        void PrintHistogram() const;

        // Menu System functions
        void DisplayMenu() const;
        void RunMenu() const;

    private:
        // Dictionary (Key = item/vegetable, value = count)
        map<string, int> itemFrequency;
};

#endif