Project Structure
array_group/
│
├── member2_array.cpp              // Main program (entry point)
├── ArrayAlgorithms.cpp            // Contains Bubble Sort, Linear Search, and Rule-Based Matching
├── ArrayAlgorithms.hpp
├── Member2_Array.hpp              // Custom dynamic array class (Member2Array)
├── Member2_DataLoader.cpp         // Loads Job & Resume CSV data
├── Member2_DataLoader.hpp
├── Member2_Models.hpp             // Job and Resume struct definitions
│
├── jobs.csv                       // Input file for job descriptions
├── resumes.csv                    // Input file for resumes
│
└── README.txt   

Algorithms Implemented:
Bubble Sort — Sort jobs/resumes by ID or title (ascending/descending)
Linear Search — Find resumes containing a specific keyword
Rule-Based Matching — Match resumes to jobs based on text overlap and skill similarity

Requirements:
Compiler: GCC / G++ supporting C++17
Recommended Environment:
Visual Studio Code (with C/C++ extension)

MSYS2 / MinGW64 (for Windows users)

Build Instructions:
1. open the member2_array folder
2. use this command in terminal
    cd .\array_group\member2_array\
3. Then compile with , g++ -std=c++17 -g member2_array.cpp Member2_DataLoader.cpp ArrayAlgorithms.cpp -o member2_array.exe
4. ./member2_array.exe to run the program

Thank you :)
