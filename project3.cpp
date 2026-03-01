/*****************************************************************************************
*  Name:        Angel Matos
*  Course:      CS210 – Programming Languages
*  Project:     Project Three – Grocery Item Tracking
*****************************************************************************************/

#include <iostream>
#include <string>
#include <fstream>  // Required for file operations
#include <limits>
#include <map>
#include <cctype>

using namespace std;

// make all the functions besides displayMenu, validateInput and main part of the class called ItemTracker
// public methods
    //findProduct
    //getProductCount
    //displayHistogram
    //readInventory
// private members 
    //private: map<string, int> itemFrequency;  // Stores item name and count
// no constructor

class ItemTracker {
    private:

    map<string, int> itemFrequency;  // Stores item name and count

    // Build helper function to handle capitalization
    string capitalize(string text) const {
        if (text.length() == 0) {
            return text; // Returns if empty
        }

        // makes every letter lowercase
        for (int i = 0; i < (int)text.length(); i++) {
            text[i] = (char)tolower((unsigned char)text[i]);
        }

        // makes the first letter uppercase
        text[0] = (char)toupper((unsigned char)text[0]);

        return text;
    }

    public:

    //menu option 1
    //print the number of items that were sold
    int findProduct(string productName) const {
        productName = capitalize(productName);

        if (itemFrequency.count(productName) == 1) {
            return itemFrequency.at(productName);
        }
        return 0;
    }

    //menu option 2
    //print the items and how many were sold
    void getProductCount() const {
        cout << "=============================\n";
        cout << "      INVENTORY CONTENT      \n";
        cout << "=============================\n";
        for (const auto& pair : itemFrequency) {
            cout << pair.first << " " << pair.second << "\n";
        } 
        cout << "=============================\n";
    }

    //menu option 3
    //print the items and how many were sold as a histogram
    void displayHistogram() const {
        cout << "=============================\n";
        cout << "      INVENTORY HISTOGRAM    \n";
        cout << "=============================\n";
        for (auto it = itemFrequency.begin(); it != itemFrequency.end(); it++) {
            string name = it->first;
            int count = it->second;
            string histogram(count, '*');
            cout << name << " " << histogram << "\n";
        } 
        cout << "=============================\n";
    }

    //opens the file to read it 
    void readInventory(string fileName) {
        
        ifstream inputFile(fileName);  // opens the file CS210_Project_Three_Input_File

        // Read the file
        if (!inputFile) {
            // If the file fails to open, stop and show an error message.
            cerr << "Error opening the file " << fileName << "\n";
            return;
        }

        itemFrequency.clear();

        string item;
        // DONE complete while loop
        while(getline(inputFile, item)) {
            if (!item.empty() && item.back() == '\r') {
                item.pop_back();
            } 
            
            if (item.empty()) continue;

            item = capitalize(item);
            itemFrequency[item]++;
        }
        // Close both files
        inputFile.close();
    }

    void backupInventory(const string& fileName) const {
        ofstream outFileName(fileName);

        if(!outFileName) {
            cerr << "Error opening the file " << fileName << "\n";
            return;
        }

        for (const auto& pair : itemFrequency) {
            outFileName << pair.first << " " << pair.second << "\n";
        }

        outFileName.close();
    }
};

//TODO
//Create a displayMenu() function
void displayMenu() {
    cout << "****************************************" << '\n';
    cout << "* 1 - Search Item                      *" << '\n';
    cout << "* 2 - Print Number Purchased of Items  *" << '\n'; 
    cout << "* 3 - Print Histogram Chart            *" << '\n';
    cout << "* 4 - Exit Program                     *" << '\n'; 
    cout << "****************************************" << '\n';
}

//TODO
//inplement function to validate the input
int validateInput(const string& prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;

        int x;

        // Try to read an integer
        if (cin >> x) {
            // Check range (inclusive)
            if (x >= minValue && x <= maxValue) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover on the line
                return x;
            }

            cout << "Invalid input. Enter a number from "
                << minValue << " to " << maxValue << ".\n";
        } else {
            cout << "Invalid input. Please enter a whole number.\n";
        }

        // Reset the stream + discard the bad line so we can try again
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    //Read the file 
        // CS210_Project_Three_Input_File.txt
    ItemTracker tracker;
    tracker.readInventory("CS210_Project_Three_Input_File.txt");
    tracker.backupInventory("frequency.dat");

    while (/*userInput != 4*/ true) {
        //call displayMenu() function HERE
        displayMenu();
        //use cin to get the user
        int userInput = validateInput("Please make a selection from the menu options:  ", 1, 4);
        //use an if statement
        // if input is 1
            // call findProduct() function
        if (userInput == 1) {
            string productName;
            cout << "Enter the name of the product: ";
            cin >> productName;

            int quantity = tracker.findProduct(productName);
            if (quantity > 0) {
                cout << productName << " : " << quantity << "\n";
            } else {
                cout << productName << " not found" <<  "\n";
            }
        }
        // else if input is 2
            // call getProductCount()
        else if (userInput == 2) {
            tracker.getProductCount();
        }
        // else if input is 3
            // call displayHistogram()
        else if (userInput == 3) {
            tracker.displayHistogram();
        }
        // else if input is 4
            // exit the program
        else if (userInput == 4) {
            cout << "Good Bye, Thank you for visiting.";
            break;
        }
    } 
    return 0;
}

