BLOOD BANK AND DONOR MANAGEMENT SYSTEM
======================================

ABOUT
-----
A menu-driven C programming mini-project for an educational demonstration.
It demonstrates donor records, simulated blood stock, donation history,
and emergency request tracking.

FILES
-----
main.c       Main menu and program control
bloodbank.h  Structures, union, declarations and function prototypes
config.c     Shared configuration variable (extern demonstration)
utility.c    Common input functions
donor.c      Donor registration and display
search.c     Donor search
stock.c      Blood stock management
donation.c   Donation history
request.c    Emergency requests and low-stock alert

COMPILE WITH GCC
----------------
gcc -std=c11 -Wall -Wextra main.c config.c utility.c donor.c search.c stock.c donation.c request.c -o bloodbank

RUN ON WINDOWS
--------------
bloodbank.exe

RUN ON LINUX / MAC
------------------
./bloodbank

DATA FILES
----------
The program creates these files in the current working directory:
donors.txt, stock.txt, donations.txt, requests.txt

IMPORTANT
---------
This is an educational simulation only. It is not a real blood-bank
or clinical decision system. Blood compatibility, donor eligibility,
collection quantities, screening, storage and transfusion decisions
must be determined by qualified medical professionals.
