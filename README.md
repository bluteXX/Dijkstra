
Mountain Pathfinding (Dijkstra's Algorithm)
A C++ program that calculates the fastest route across a 2D topographic grid. It uses a custom-built Min-Heap priority queue (Kopiec) to implement Dijkstra's algorithm. The map includes walking traversal costs based on elevation and scheduled "ski lifts" (teleporters) that can speed up travel.

🚀 Quick Start
Bash
g++ main.cpp -o pathfinder
./pathfinder < input.txt
🧠 Movement Mechanics & Costs
The algorithm calculates time (cost) based on two methods of travel:

Walking (4 Directions):

Flat or Downhill: Takes exactly 1 time unit.

Uphill: Takes (Height Difference) + 1 time units.

Ski Lifts (Wyciag):

Lifts teleport you from a specific start coordinate to an end coordinate.

They run on a schedule (interwal). You must wait for the next departure based on your current arrival time.

Total cost = Wait Time + Travel Time.

📥 Input Format
The program expects data via standard input (std::cin / scanf) in the following exact order:

Grid Size: [width] [height]

Coordinates: [startX] [startY] [targetX] [targetY]

Lift Count: [number_of_lifts]

Lift Data: (One line per lift, repeated number_of_lifts times)

[startX] [startY] [endX] [endY] [travel_time] [departure_interval]

Height Map: [height] rows, each containing [width] integers representing the elevation of each grid cell.

📤 Output
The program outputs a single integer to standard output: the minimum time required to reach the target coordinates.
