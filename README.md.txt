# SLS Tracker

A C program that tracks and logs SLS-style skate competition events and computes cumulative scores.

## Features
- Logs skater tricks
- Logs skater profiles
- Displays current scores
- Calculates a winner
- Supports game saves and loads
- Supports skater profile saves and loads

## Motivation
This project was built to practice core C concepts such as:
- structs
- functions
- control flow
- basic program organization
- basic file I/O

## How to Compile and Run
```bash
gcc sls.c slsmain.c -o sls_tracker
./sls_tracker