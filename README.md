# Battleships Simulator & Statistics

## Overview
This project implements a simulation of the classic **Battleships** game,
followed by a statistical analysis module secured by the **Hill Cipher**
encryption algorithm. The program simulates matches between two players on
dynamically allocated grids, calculates performance metrics, and processes
encrypted queries regarding game statistics.

## Project Structure
The project is modularized into the following components:

* **`battleships.c`**: The main entry point. It orchestrates the game flow,
    handles input/output, and manages the logic for processing both plain and
    encrypted statistical queries.
* **`game.c / game.h`**: Handles the core game mechanics. This includes:
    * Dynamic allocation of game boards.
    * Validating and placing ships (Albacore, Laffey, Belfast, Yamato, Shinano).
    * Executing attacks and tracking hits/misses.
* **`extension.c / extension.h`**: Implements the statistical logic.
    It calculates player accuracy and solves complex queries (minimum
    hits needed to reach a target accuracy) using sorting and mathematical 
    approximations.
* **`hill_cipher.c / hill_cipher.h`**: Implements the Hill Cipher algorithm.
    It handles matrix multiplication, determinant calculation, modular
    arithmetic (modulo 37), and finding the modular inverse matrix for
    decryption.

## Functionality, Input, and Output

### Functionality
* **Game Simulation**: Executes a Battleships simulation on $N \times M$ grids using full dynamic memory allocation.
* **Ship Management**: Handles five ship types (Shinano, Yamato, Belfast, Laffey, Albacore) with lengths from 1 to 5.
* **Statistics & Security**: Calculates match accuracy and processes performance queries secured by the Hill Cipher algorithm (modulo 37).

### Expected Input
* **Game Data**: Number of matches $J$, followed by grid dimensions $N$ and $M$ for each session.
* **Placement & Combat**: Ship configurations (Type, Orientation, $X, Y$) and alternating attack coordinates.
* **Encrypted Commands**: An encryption key (or "-" for plain text) followed by specific player statistics queries, ending with 'Q'.

### Expected Output
* **Grids & Feedback**: Displays initial game boards and real-time messages for hits, misses, or destroyed ships.
* **Game Results**: Announces the winner of each round and the final match victor.
* **Statistical Reports**: Outputs requested accuracy metrics and query results, encrypted or in plain text based on the input key.

## Compilation and Execution
A `Makefile` is provided to compile and clean the project.

#### **Created by Spinu Rares.**
