#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include <climits>

/*
 * ============================================================
 *  Custom Min-Heap with O(log n) Decrease-Key
 *  Used by Dijkstra's Algorithm
 *  indexMap tracks each station's position in the heap array
 *  so updatePriority is O(log n) instead of O(n)
 * ============================================================
 */

class Heap {
public:
    std::vector<std::pair<int, std::string>> data; // {distance, stationName}
    std::unordered_map<std::string, int> indexMap; // stationName -> index in heap

    bool isEmpty() { return data.empty(); }
    int size()     { return (int)data.size(); }

    void add(const std::string& station, int dist) {
        data.push_back({dist, station});
        indexMap[station] = (int)data.size() - 1;
        bubbleUp((int)data.size() - 1);
    }

    std::pair<int, std::string> remove() {
        std::pair<int, std::string> top = data[0];
        indexMap.erase(top.second);
        if (data.size() == 1) { data.pop_back(); return top; }
        data[0] = data.back();
        indexMap[data[0].second] = 0;
        data.pop_back();
        sinkDown(0);
        return top;
    }

    void updatePriority(const std::string& station, int newDist) {
        if (indexMap.find(station) == indexMap.end()) return;
        int idx = indexMap[station];
        if (newDist < data[idx].first) {
            data[idx].first = newDist;
            bubbleUp(idx);
        }
    }

    bool contains(const std::string& station) {
        return indexMap.count(station) > 0;
    }

private:
    void bubbleUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (data[parent].first > data[idx].first) {
                swapNodes(idx, parent);
                idx = parent;
            } else break;
        }
    }

    void sinkDown(int idx) {
        int n = (int)data.size();
        while (true) {
            int smallest = idx;
            int l = 2*idx+1, r = 2*idx+2;
            if (l < n && data[l].first < data[smallest].first) smallest = l;
            if (r < n && data[r].first < data[smallest].first) smallest = r;
            if (smallest == idx) break;
            swapNodes(idx, smallest);
            idx = smallest;
        }
    }

    void swapNodes(int i, int j) {
        indexMap[data[i].second] = j;
        indexMap[data[j].second] = i;
        std::swap(data[i], data[j]);
    }
};
