SLEEPING BARBER PROBLEM 

Author: Jordan Bonfim
Date: 31/10/2025
Description: Implementation of "Sleeping Barber Problem" 
using Monitors and POSIX Threads (pthread) with C.

------------------------------------------------------------
1. DESCRIPTION
------------------------------------------------------------
In a barbershop:

- There is 1 barber, 1 barber chair, and N waiting chairs.
- If there are no clients, the barber sleeps.
- When a client arrives:
  - If there is an empty chair, they wait.
  - If there are no chairs, the client leaves.
- When a client sits, the barber wakes up (if sleeping) and cuts hair.
- When the barber finishes, the client leaves and the next one is served.

------------------------------------------------------------
2. PROJECT STRUCTURE
------------------------------------------------------------
main.c                Program entry point (creates threads)
monitor.c             Implementation of concurrency control (monitor)
resource_monitor.h    Header file with declarations
makefile              Automates compilation, execution, and cleaning
README.txt            Documentation

------------------------------------------------------------
3. HOW TO COMPILE AND RUN
------------------------------------------------------------

1. To compile:
   make

2. To run:
   ./barbeiro
   or
   make run

3. To clean:
   make clean
