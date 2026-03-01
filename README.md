# Project Three – Grocery Item Tracking (CS210)

## Summary (What the Project Solves)
This program reads a text file of grocery items and counts how many times each item appears. It stores the totals in a `map`, then displays a menu that allows the user to search for an item, print all item counts, or view a simple histogram using `*`. It solves the problem of manually counting items, which takes time and can lead to mistakes.

## What I Did Well
I kept the code organized by avoiding putting everything inside `main()`. I moved the main logic into the `ItemTracker` class, used a `map` to track item counts efficiently, and added input validation so the program does not break when incorrect input is entered. I also created a helper function to capitalize item names to keep the data consistent.

## Where I Could Improve
I would improve how the program reads product names from user input. Currently, it uses `cin >> productName`, which does not correctly handle item names with spaces. Replacing it with `getline()` would allow full product names to be read properly and make the program more reliable.

## Most Challenging Part
The most challenging part was handling file reading and counting correctly. I needed to make sure blank lines were not counted and fix the `\r` character issue so item names were not stored incorrectly. I solved this by testing the file line by line, printing values when something looked wrong, and adding checks like `pop_back()` and `continue` until the results matched expectations. Input validation was also challenging, but I learned how to clear and ignore invalid input so the program continues running correctly.

## Transferable Skills
- Using a `map` to store and track data counts  
- Reading and processing data from files  
- Implementing input validation  
- Debugging step by step to find logic errors  

## Maintainability and Readability
The program is structured so that the main logic is inside the `ItemTracker` class, while the menu display and input validation are separate functions. This separation makes the code easier to read, maintain, and update in the future.
