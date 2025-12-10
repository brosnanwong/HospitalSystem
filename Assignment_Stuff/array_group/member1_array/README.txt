-- How to Compile and Run (in a bash or git-bash terminal) --

Please ensure you have g++ (supporting C++17) installed and available in your terminal's PATH.
These commands must be run from the root project folder (the one that contains the 'array_group' directory).

1. 
To COMPILE the program:
Please copy and paste this entire command into your terminal:
g++ -std=c++17 -O2 -Wall -Wextra -Iarray_group/member1_array array_group/member1_array/DataLoader.cpp array_group/member1_array/Member1Algorithms.cpp array_group/member1_array/main.cpp -o array_group/member1_array/member1_bench
(This will create an executable file named 'member1_bench' inside the 'array_group/member1_array' directory.)

2. 
To RUN the benchmark program:
After compiling successfully, run the following command to execute the benchmark and see the performance output:
./array_group/member1_array/member1_bench