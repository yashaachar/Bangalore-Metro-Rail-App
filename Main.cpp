// Test PR for CodeSentinel review

/*
 * ================================================================
 *  BANGALORE NAMMA METRO RAIL APP
 *  Language  : C++
 *  DSA Used  : Graph (Adjacency List), Min-Heap, Dijkstra,
 *              BFS, DFS, Hash Maps, Stack
 *
 *  Lines Covered:
 *    Purple Line (Line 1) : Whitefield <-> Challaghatta
 *    Green  Line (Line 2) : Nagasandra <-> Silk Institute
 *
 *  Compile (VS Code terminal - Windows):
 *    g++ Main.cpp -o metro
 *    metro.exe
 * ================================================================
 */

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <climits>
#include <algorithm>
#include <iomanip>
#include "Heap.h"

using namespace std;

// ---------------------------------------------------------------
//  Station struct
// ---------------------------------------------------------------
struct Station {
    string name;
    string line;        // "Purple", "Green", or "Purple+Green"
    bool isInterchange;
};

// ---------------------------------------------------------------
//  Graph class
// ---------------------------------------------------------------
class Graph {
public:
    unordered_map<string, Station>                  stations;
    unordered_map<string, vector<pair<string,int>>> adjList;

    void addStation(const string& name, const string& line, bool interchange = false) {
        stations[name] = {name, line, interchange};
        if (adjList.find(name) == adjList.end())
            adjList[name] = {};
    }

    void addEdge(const string& u, const string& v, int dist) {
        adjList[u].push_back({v, dist});
        adjList[v].push_back({u, dist});
    }

    bool stationExists(const string& name) {
        return stations.count(name) > 0;
    }

    // -----------------------------------------------------------
    //  DIJKSTRA'S ALGORITHM  -  O((V+E) log V)
    // -----------------------------------------------------------
    pair<unordered_map<string,int>, unordered_map<string,string>>
    dijkstra(const string& src) {
        unordered_map<string, int>    dist;
        unordered_map<string, string> parent;
        Heap heap;

        for (auto& [name, _] : stations) {
            dist[name]   = INT_MAX;
            parent[name] = "";
        }
        dist[src] = 0;
        heap.add(src, 0);

        while (!heap.isEmpty()) {
            auto [d, u] = heap.remove();
            if (d > dist[u]) continue;

            for (auto& [v, weight] : adjList[u]) {
                int newDist = dist[u] + weight;
                if (newDist < dist[v]) {
                    dist[v]   = newDist;
                    parent[v] = u;
                    if (heap.contains(v))
                        heap.updatePriority(v, newDist);
                    else
                        heap.add(v, newDist);
                }
            }
        }
        return {dist, parent};
    }

    // -----------------------------------------------------------
    //  BFS  -  counts station hops
    // -----------------------------------------------------------
    int bfsHops(const string& src, const string& dest) {
        unordered_map<string, bool> visited;
        queue<pair<string, int>> q;
        q.push({src, 0});
        visited[src] = true;

        while (!q.empty()) {
            auto [node, hops] = q.front(); q.pop();
            if (node == dest) return hops;
            for (auto& [nbr, _] : adjList[node]) {
                if (!visited[nbr]) {
                    visited[nbr] = true;
                    q.push({nbr, hops + 1});
                }
            }
        }
        return -1;
    }

    // -----------------------------------------------------------
    //  DFS  -  all reachable stations
    // -----------------------------------------------------------
    vector<string> dfsReachable(const string& src) {
        unordered_map<string, bool> visited;
        vector<string> result;
        stack<string> stk;
        stk.push(src);

        while (!stk.empty()) {
            string node = stk.top(); stk.pop();
            if (visited[node]) continue;
            visited[node] = true;
            result.push_back(node);
            for (auto& [nbr, _] : adjList[node])
                if (!visited[nbr]) stk.push(nbr);
        }
        return result;
    }

    // -----------------------------------------------------------
    //  Path reconstruction from parent map
    // -----------------------------------------------------------
    vector<string> getPath(const string& src, const string& dest,
                           unordered_map<string,string>& parent) {
        vector<string> path;
        string cur = dest;
        while (cur != "") {
            path.push_back(cur);
            cur = parent[cur];
        }
        reverse(path.begin(), path.end());
        if (path.empty() || path[0] != src) return {};
        return path;
    }
};

// ---------------------------------------------------------------
//  Fare Calculator (Namma Metro slab system)
// ---------------------------------------------------------------
int calculateFare(int distanceUnits) {
    double km = distanceUnits * 0.9;
    if (km <= 2)  return 10;
    if (km <= 4)  return 15;
    if (km <= 6)  return 20;
    if (km <= 8)  return 25;
    if (km <= 10) return 30;
    if (km <= 14) return 35;
    if (km <= 18) return 40;
    if (km <= 22) return 45;
    return 50;
}

// ---------------------------------------------------------------
//  Build Metro Network
// ---------------------------------------------------------------
Graph buildMetroGraph() {
    Graph g;

    // PURPLE LINE (East <-> West)
    vector<string> purpleLine = {
        "Whitefield(Kadugodi)", "Pattandur Agrahara", "Kadugodi",
        "Venkateshpura", "Hope Farm Junction", "Channasandra",
        "Nallurhalli", "Kundalahalli", "Brookefield", "ITPL",
        "Dooravaninagar", "Benniganahalli", "Baiyappanahalli",
        "Swami Vivekananda Road", "Indiranagar", "Halasuru",
        "Trinidad", "MG Road", "Cubbon Park", "Vidhana Soudha",
        "Sir M Visveshwaraya", "Majestic(KSR)",
        "City Railway Station", "Magadi Road", "Hosahalli",
        "Vijayanagar", "Attiguppe", "Deepanjali Nagar",
        "Mysuru Road", "Kengeri Bus Terminal", "Kengeri", "Challaghatta"
    };
    for (auto& s : purpleLine) {
        bool ic = (s == "Majestic(KSR)");
        g.addStation(s, ic ? "Purple+Green" : "Purple", ic);
    }
    for (int i = 0; i+1 < (int)purpleLine.size(); i++)
        g.addEdge(purpleLine[i], purpleLine[i+1], 1);

    // GREEN LINE (North <-> South)
    vector<string> greenLine = {
        "Nagasandra", "Dasarahalli", "Jalahalli", "Peenya Industry",
        "Peenya", "Goraguntepalya", "Yeshwanthpur",
        "Sandal Soap Factory", "Mahalakshmi", "Rajajinagar",
        "Kuvempu Road", "Srirampura", "Mantri Square Sampige Road",
        "Majestic(KSR)", "Chickpete", "Krishna Rajendra Market",
        "National College", "Lalbagh", "South End Circle",
        "Jayanagar", "RV Road", "Banashankari",
        "Jayaprakash Nagar", "Yelachenahalli", "Konanakunte Cross",
        "Doddakallasandra", "Vajrahalli", "Thalaghattapura",
        "Silk Institute"
    };
    for (auto& s : greenLine) {
        if (!g.stationExists(s)) {
            bool ic = (s == "Majestic(KSR)");
            g.addStation(s, ic ? "Purple+Green" : "Green", ic);
        }
    }
    for (int i = 0; i+1 < (int)greenLine.size(); i++)
        g.addEdge(greenLine[i], greenLine[i+1], 1);

    return g;
}

// ---------------------------------------------------------------
//  Display helpers  (plain ASCII only - works on all terminals)
// ---------------------------------------------------------------
void printLine(char c, int n) {
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

void printHeader() {
    cout << "\n";
    printLine('=', 58);
    cout << "     NAMMA METRO BANGALORE - RAIL APP\n";
    cout << "     Shortest Route + Fare Calculator  (C++ DSA)\n";
    printLine('=', 58);
    cout << "\n";
}

void printMetroMap() {
    cout << "\n";
    printLine('=', 62);
    cout << "                  NAMMA METRO MAP\n";
    printLine('-', 62);
    cout << "  PURPLE LINE (East <---> West)\n";
    cout << "  Whitefield(Kadugodi) ---------> Challaghatta\n";
    cout << "  Via: Baiyappanahalli, Indiranagar, MG Road,\n";
    cout << "       [MAJESTIC], Mysuru Road, Kengeri\n";
    printLine('-', 62);
    cout << "  GREEN LINE (North <---> South)\n";
    cout << "  Nagasandra ----------------------> Silk Institute\n";
    cout << "  Via: Yeshwanthpur, Rajajinagar,\n";
    cout << "       [MAJESTIC], Lalbagh, Jayanagar, Yelachenahalli\n";
    printLine('-', 62);
    cout << "  ** Majestic (KSR) = INTERCHANGE (Both Lines) **\n";
    printLine('=', 62);
    cout << "\n";
}

void printAllStations(const Graph& g) {
    cout << "\n";
    printLine('-', 55);
    cout << "  PURPLE LINE STATIONS\n";
    printLine('-', 55);
    int cnt = 1;
    vector<string> purpleOrder = {
        "Whitefield(Kadugodi)","Pattandur Agrahara","Kadugodi","Venkateshpura",
        "Hope Farm Junction","Channasandra","Nallurhalli","Kundalahalli",
        "Brookefield","ITPL","Dooravaninagar","Benniganahalli","Baiyappanahalli",
        "Swami Vivekananda Road","Indiranagar","Halasuru","Trinidad","MG Road",
        "Cubbon Park","Vidhana Soudha","Sir M Visveshwaraya","Majestic(KSR)",
        "City Railway Station","Magadi Road","Hosahalli","Vijayanagar","Attiguppe",
        "Deepanjali Nagar","Mysuru Road","Kengeri Bus Terminal","Kengeri","Challaghatta"
    };
    for (auto& s : purpleOrder)
        cout << "  " << setw(3) << cnt++ << ". " << s
             << (g.stations.at(s).isInterchange ? "  << INTERCHANGE >>" : "") << "\n";

    cout << "\n";
    printLine('-', 55);
    cout << "  GREEN LINE STATIONS\n";
    printLine('-', 55);
    cnt = 1;
    vector<string> greenOrder = {
        "Nagasandra","Dasarahalli","Jalahalli","Peenya Industry","Peenya",
        "Goraguntepalya","Yeshwanthpur","Sandal Soap Factory","Mahalakshmi",
        "Rajajinagar","Kuvempu Road","Srirampura","Mantri Square Sampige Road",
        "Majestic(KSR)","Chickpete","Krishna Rajendra Market","National College",
        "Lalbagh","South End Circle","Jayanagar","RV Road","Banashankari",
        "Jayaprakash Nagar","Yelachenahalli","Konanakunte Cross","Doddakallasandra",
        "Vajrahalli","Thalaghattapura","Silk Institute"
    };
    for (auto& s : greenOrder)
        cout << "  " << setw(3) << cnt++ << ". " << s
             << (g.stations.at(s).isInterchange ? "  << INTERCHANGE >>" : "") << "\n";
    cout << "\n";
}

void printRoute(const vector<string>& path, const Graph& g,
                int totalDist, int fare) {
    cout << "\n";
    printLine('=', 55);
    cout << "           *** SHORTEST ROUTE FOUND ***\n";
    printLine('=', 55);
    cout << "\n";

    for (int i = 0; i < (int)path.size(); i++) {
        const string& s   = path[i];
        const Station& st = g.stations.at(s);

        if (st.isInterchange && i > 0 && i < (int)path.size()-1) {
            cout << "  |\n";
            cout << "  |--- [LINE CHANGE at " << s << "] ---\n";
            cout << "  |\n";
        }

        string lineTag = "[" + st.line + "]";
        if (i == 0)
            cout << "  [SOURCE]  " << s << "  " << lineTag << "\n";
        else if (i == (int)path.size()-1)
            cout << "  [DEST  ]  " << s << "  " << lineTag << "\n";
        else
            cout << "  |  Stop " << setw(2) << i << ": " << s << "  " << lineTag << "\n";
    }

    cout << "\n";
    printLine('-', 55);

    int interchangeCount = 0;
    for (auto& s : path)
        if (g.stations.at(s).isInterchange) interchangeCount++;

    cout << "  Total Stations : " << path.size() << "\n";
    cout << "  Distance       : ~" << fixed << setprecision(1)
         << (totalDist * 0.9) << " km\n";
    cout << "  Fare           : Rs." << fare << "\n";
    cout << "  Interchanges   : " << interchangeCount << "\n";
    printLine('-', 55);
    cout << "\n";
}

void printMenu() {
    printLine('-', 38);
    cout << "           MAIN MENU\n";
    printLine('-', 38);
    cout << "  1. Show Metro Map\n";
    cout << "  2. List All Stations\n";
    cout << "  3. Find Shortest Route + Fare\n";
    cout << "  4. Station Hops (BFS)\n";
    cout << "  5. DFS Reachable Stations\n";
    cout << "  6. Exit\n";
    printLine('-', 38);
    cout << "  Enter choice: ";
}

// ---------------------------------------------------------------
//  MAIN
// ---------------------------------------------------------------
int main() {
    Graph metro = buildMetroGraph();
    printHeader();

    int choice;
    do {
        printMenu();
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            printMetroMap();

        } else if (choice == 2) {
            printAllStations(metro);

        } else if (choice == 3) {
            string src, dest;
            cout << "\n  Enter Source Station      : ";
            getline(cin, src);
            cout << "  Enter Destination Station : ";
            getline(cin, dest);

            if (!metro.stationExists(src)) {
                cout << "\n  ERROR: Station not found -> " << src << "\n\n";
                continue;
            }
            if (!metro.stationExists(dest)) {
                cout << "\n  ERROR: Station not found -> " << dest << "\n\n";
                continue;
            }
            if (src == dest) {
                cout << "\n  Source and Destination are the same!\n\n";
                continue;
            }

            cout << "\n  Running Dijkstra's Algorithm...\n";
            auto [distMap, parentMap] = metro.dijkstra(src);

            if (distMap[dest] == INT_MAX) {
                cout << "\n  ERROR: No route found.\n\n";
                continue;
            }

            vector<string> path = metro.getPath(src, dest, parentMap);
            int fare = calculateFare(distMap[dest]);
            printRoute(path, metro, distMap[dest], fare);

        } else if (choice == 4) {
            string src, dest;
            cout << "\n  Enter Source Station      : ";
            getline(cin, src);
            cout << "  Enter Destination Station : ";
            getline(cin, dest);

            if (!metro.stationExists(src) || !metro.stationExists(dest)) {
                cout << "\n  ERROR: One or both stations not found.\n\n";
                continue;
            }
            int hops = metro.bfsHops(src, dest);
            cout << "\n  BFS Result: " << hops << " hops from ["
                 << src << "] to [" << dest << "]\n\n";

        } else if (choice == 5) {
            string src;
            cout << "\n  Enter Station for DFS : ";
            getline(cin, src);

            if (!metro.stationExists(src)) {
                cout << "\n  ERROR: Station not found.\n\n";
                continue;
            }
            vector<string> reachable = metro.dfsReachable(src);
            cout << "\n  DFS from [" << src << "] -> "
                 << reachable.size() << " stations reachable:\n\n";
            for (int i = 0; i < (int)reachable.size(); i++)
                cout << "  " << setw(3) << (i+1) << ". " << reachable[i] << "\n";
            cout << "\n";

        } else if (choice == 6) {
            cout << "\n  Thank you for using Namma Metro App! Goodbye.\n\n";
        } else {
            cout << "\n  Invalid choice. Please enter 1-6.\n\n";
        }

    } while (choice != 6);

    return 0;
}
