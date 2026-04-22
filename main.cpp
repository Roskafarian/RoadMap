/**
Author: Ell Roska
Date: 14 April, 2026
Description: Outline necessary functions and menus for a corner grocer to accurately track sold 
             produce in both integer and histogram formats while creating a backup .dat file with an 
             accumulated dictionary with key-value pairs
*/
#include "CornerGrocer.h"
/**
Create main function with tracker as my class object
Read the input text file
Run the menu for the user to interact with the program
*/
int main() {
   CornerGrocer tracker;

   tracker.ReadTextInputFile("CS210_Project_Three_Input_File.txt");
   tracker.RunMenu();

   return 0;
}