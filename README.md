Steps to run these examples: 
# First, ensure you've compiled the code

Run the gcc command to compile the c file. 
Ex1: gcc -O0 -o ex1 ex1.c
Ex2: gcc -o0 -mavx2 -o ex2 ex2.c
Ex3: gcc -o0 -mavx2 -o ex3 ex3.c
Ex4: gcc -o0 -mavx512f -o ex4 ex4.c
Ex5: gcc -o0 -mavx2 -o ex5 ex5.c

# Run the C executable to generate ex*.csv
./ex1 -> ex1.csv
./ex2 -> ex2.csv
./ex3 -> ex3.csv
./ex4 -> ex4.csv
./ex5 -> ex5.csv

# Run the Python script to generate the plot after generating the csv file
python3 plot.py 
