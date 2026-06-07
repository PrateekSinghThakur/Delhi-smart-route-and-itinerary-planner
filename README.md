# Delhi-smart-route-and-itinerary-planner# 🗺️ Delhi Smart Route & Itinerary Planner


## 📌 Overview

Delhi Smart Route & Itinerary Planner is a C++ application that generates optimized travel routes, full-day city tours, activity schedules, and theme-based itineraries using graph algorithms and data structures.

Unlike traditional route planners that only provide navigation, the system combines shortest-path computation, traffic-aware routing, activity scheduling, and tour optimization to create a complete travel experience.

The project models Delhi as a graph where locations act as nodes and roads act as weighted edges, enabling efficient route planning and travel optimization.

---

## ✨ Features

- 🗺️ Graph-based Delhi map representation
- 🚦 Traffic-aware route planning
- 📍 Shortest path computation using Dijkstra's Algorithm
- ⚡ Fastest route discovery using time-based path evaluation
- 🧳 Full-day city tour generation using TSP
- 🎯 Activity scheduling using Greedy Algorithms
- 🏛️ Theme-based itineraries (Heritage, Food, Shopping, Nightlife)
- 📊 Travel optimization and itinerary generation
- 👤 User management and travel history
- 💾 Persistent storage using file handling

---

## 📸 Demo
### 📍 Route Optimization
<table>
<tr>
<td align="center">
<img width="539" height="349" alt="image" src="https://github.com/user-attachments/assets/7ec90b7c-9d24-41fc-9bf4-bf733974ffd3" />
<br>
<em>Full City Tour (TSP)</em>
</td>

<td align="center">
<img width="545" height="330" alt="image" src="https://github.com/user-attachments/assets/fe4ecf90-68fe-4bba-ab2e-0fe23ead6ceb" />
<br>
<em>Shortest Path Visualization</em>
</td>
</tr>
</table>

### 📱 User Experience
<table>
<tr>
<td valign="top" width="50%" align="center">

<img width="523" height="317" alt="image" src="https://github.com/user-attachments/assets/7cc0bfea-4741-434a-8f85-6739b9446c8e" />
<br>
<em>User Login & Authentication System</em>

<br><br>

<img width="507" height="235" alt="image" src="https://github.com/user-attachments/assets/f2858e86-6e18-4f83-a677-c74a5e876629" />
<br>
<em>Travel History & Saved Itineraries</em>

</td>

<td valign="top" width="50%" align="center">

<img width="577" height="392" alt="image" src="https://github.com/user-attachments/assets/987d3993-b785-4779-8f3f-1902ac42b8e8" />
<br>
<em>Interactive Menu with Route Planning, Traffic Analysis & Itinerary Generation</em>

</td>
</tr>
</table>


---

## 🛠️ Tech Stack

| Technology | Purpose |
|------------|---------|
| C++ | Core development |
| STL | Data structures and algorithms |
| Raylib | Graphical visualization |
| File Handling | User data and itinerary storage |
| Graph Algorithms | Routing and optimization |

---

## 🏗️ Core Data Structures

### Graph (Adjacency Matrix)
Represents Delhi's road network.

- Nodes → Tourist locations
- Edges → Road connections
- Weights → Distance or travel time

### Priority Queue
Used in Dijkstra's Algorithm for efficient shortest-path computation.

### Arrays & Vectors
Store activities, locations, routes, and itineraries.

### Stack & Queue
Support graph traversal and route exploration.

### File Streams
Used for logging, itinerary storage, and user history management.

---

## 🚀 Algorithms Implemented

### 📍 Dijkstra's Algorithm

Computes the shortest distance between two locations.

**Complexity:** `O(E log V)`

---

### ⚡ Fastest Path Search

Evaluates multiple routes and identifies the quickest travel path based on time and traffic conditions.

---

### 🧳 Travelling Salesman Problem (TSP)

Generates an optimized full-day tour covering multiple attractions while minimizing travel cost.

---

### 🎯 Greedy Activity Selection

Schedules the maximum number of non-overlapping activities within a day.

---

### ⚡ Quicksort

Sorts activities based on finishing time before scheduling.

**Average Complexity:** `O(n log n)`

---

## 🎨 Theme-Based Routes

Users can generate curated travel circuits such as:

- 🏛️ Heritage Tours
- 🍜 Food Trails
- 🛍️ Shopping Circuits
- 🌃 Nightlife Routes

Each route is optimized using graph traversal and scheduling techniques.

---

## 🚦 Traffic Simulation

The planner dynamically adjusts route weights to simulate:

- Road congestion
- Peak-hour traffic
- Travel delays

This allows route recommendations to adapt to changing traffic conditions and produce more realistic travel plans.

---

## ▶️ Getting Started

### Prerequisites

- C++14 or later
- Raylib
- MinGW / g++

### Build

```bash
g++ main.cpp -o planner -lraylib
```

### Run

```bash
./planner
```

---
