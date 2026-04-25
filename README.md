# 🚇 Bangalore Namma Metro Rail App

A **C++ console application** that finds the **shortest route and fare** between any two stations on Bangalore's Namma Metro network — built entirely using core Data Structures and Algorithms.

---

## 🎯 What It Does

- Enter any **Source** and **Destination** station
- Get the **shortest route** with every stop listed
- Automatic **line change detection** at Majestic (KSR)
- **Fare calculation** based on real Namma Metro slab system
- **Distance in km** between the two stations

### Sample Output
```
  [SOURCE]  Indiranagar  [Purple]
  |  Stop  1: Halasuru  [Purple]
  |  Stop  2: Trinidad  [Purple]
  |  Stop  3: MG Road  [Purple]
  |  Stop  4: Cubbon Park  [Purple]
  |  Stop  5: Vidhana Soudha  [Purple]
  |  Stop  6: Sir M Visveshwaraya  [Purple]
  |
  |--- [LINE CHANGE at Majestic(KSR)] ---
  |
  |  Stop  7: Majestic(KSR)  [Purple+Green]
  |  Stop  8: Chickpete  [Green]
  |  Stop  9: Krishna Rajendra Market  [Green]
  |  Stop 10: National College  [Green]
  |  Stop 11: Lalbagh  [Green]
  |  Stop 12: South End Circle  [Green]
  [DEST  ]  Jayanagar  [Green]

  Total Stations : 14
  Distance       : ~11.7 km
  Fare           : Rs.35
  Interchanges   : 1
```

---

## 🧠 Data Structures & Algorithms Used

| DSA Concept | How It's Used | Time Complexity |
|---|---|---|
| **Graph (Adjacency List)** | Metro network modelled as weighted undirected graph | O(V + E) space |
| **Dijkstra's Algorithm** | Finds shortest path between source and destination | O((V+E) log V) |
| **Custom Min-Heap** | Priority queue for Dijkstra with decrease-key support | O(log n) per operation |
| **BFS** | Counts minimum station hops between two stations | O(V + E) |
| **DFS** | Explores all reachable stations from a source | O(V + E) |
| **Hash Map** | O(1) station lookup, visited tracking, parent map | O(1) average |
| **Stack** | Path reconstruction in DFS | O(V) |

> The custom Min-Heap (`Heap.h`) supports **O(log n) decrease-key** using an index map — this is what makes Dijkstra truly efficient instead of the lazy deletion approach.

---

## 🗺️ Metro Network Coverage

```
PURPLE LINE (East <---> West)  —  32 Stations
Whitefield(Kadugodi) ---------> Challaghatta
Via: Baiyappanahalli, Indiranagar, MG Road, [MAJESTIC], Mysuru Road, Kengeri

GREEN LINE (North <---> South)  —  29 Stations
Nagasandra ----------------------> Silk Institute
Via: Yeshwanthpur, Rajajinagar, [MAJESTIC], Lalbagh, Jayanagar, Yelachenahalli

** Majestic (KSR) = INTERCHANGE station connecting both lines **
```

**Total: 61 real Namma Metro stations**

---

## 💰 Fare Chart (Namma Metro Slab System)

| Distance | Fare |
|---|---|
| Up to 2 km | Rs. 10 |
| 2 – 4 km | Rs. 15 |
| 4 – 6 km | Rs. 20 |
| 6 – 8 km | Rs. 25 |
| 8 – 10 km | Rs. 30 |
| 10 – 14 km | Rs. 35 |
| 14 – 18 km | Rs. 40 |
| 18 – 22 km | Rs. 45 |
| Above 22 km | Rs. 50 |

---

## 📁 Project Structure

```
Bangalore-Metro-Rail-App/
├── Main.cpp      — Graph, Dijkstra, BFS, DFS, Fare logic, Menu UI
├── Heap.h        — Custom Min-Heap with O(log n) decrease-key
└── README.md
```

---

## ▶️ How to Run

**Requirements:** g++ compiler (MinGW on Windows / g++ on Linux/Mac)

```bash
# Clone the repo
git clone https://github.com/yashaachar/Bangalore-Metro-Rail-App.git
cd Bangalore-Metro-Rail-App

# Compile
g++ Main.cpp -o metro

# Run (Windows)
metro.exe

# Run (Linux / Mac)
./metro
```

---

## 🖥️ Menu Options

```
1. Show Metro Map
2. List All Stations
3. Find Shortest Route + Fare     <-- main feature
4. Station Hops (BFS)
5. DFS Reachable Stations
6. Exit
```

---

## 🔑 Key Implementation Detail

The most important part of this project is the **custom Min-Heap in `Heap.h`**.

Most Dijkstra implementations use a simple priority queue with lazy deletion — O(E log E). This implementation uses an **index map** that tracks every station's position inside the heap array, enabling true **O(log n) decrease-key** and achieving the optimal **O((V+E) log V)** time complexity.

```cpp
void updatePriority(const string& station, int newDist) {
    int idx = indexMap[station];   // O(1) lookup
    data[idx].first = newDist;
    bubbleUp(idx);                 // O(log n)
}
```

---

## 🚀 Tech Stack

- **Language:** C++
- **STL Used:** unordered_map, vector, queue, stack, pair
- **IDE:** VS Code
- **Compiler:** g++ (MinGW)

---

## 👨‍💻 Author

**Yasha Achar**
- GitHub: [@yashaachar](https://github.com/yashaachar)

---

> Built as a DSA portfolio project demonstrating real-world application of Graph algorithms and custom data structures.
