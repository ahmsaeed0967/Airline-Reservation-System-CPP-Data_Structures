# ✈️ Airline Reservation System (C++)

Welcome to the Airline Reservation System! This is a fully modular C++ project designed for our **Data Structures** course at FAST NUCES Islamabad. It models real-world flight networks using dynamic graphs and constraints.

![Demo of a route search](docs/demo.gif)

[Watch the full demo video](https://cdn.jsdelivr.net/gh/ahmsaeed0967/Airline-Reservation-System-CPP-Data_Structures@main/docs/demo.mp4) (94 seconds, with captions)

## 🛠️ System Architecture & Modularity
To ensure clean code and professional standards, the project is divided into dedicated modules:
- **/auth**: Handles user authentication, login roles, and robust input validation.
- **/core**: The main engine. Parses system files (`Flights.txt`, `HotelCharges_perday.txt`), generates route sub-graphs, and runs core sorting routines.
- **/models**: Defines data structures like `Node` (representing Cities) and `Edge` (representing Flight routes).
- **/utils**: Helper functions for string processing, calculations, and date/time formatting.

## 📊 Core Data Structures & Logic
1. **Graph Representation:** Modeled using a dynamic **Adjacency List** where each city tracks its outgoing flights recursively.
2. **Pathfinding (DFS):** Uses **Depth-First Search (DFS)** with backtracking to explore all available flight routes between a source and destination.
3. **Sorting & Optimization:** Features algorithms to filter and rank flights based on **Minimum Cost** or **Shortest Travel Time**.
4. **Business Rules:** Automatically handles a **12-hour transit rule**, computing and adding overnight hotel stay costs to the final ticket bill if necessary.

## 🚀 How to Run
1. Clone or download this repository.
2. Open your terminal in the project directory.
3. Compile using any standard C++ compiler:
   ```bash
   g++ main.cpp core/*.cpp utils/*.cpp -o AirlineSystem
   ```
4. Run it from the project folder, so it can find the data files:
   ```bash
   ./AirlineSystem
   ```
