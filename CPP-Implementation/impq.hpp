#include <vector>
#include <unordered_map>
#include <algorithm>

class IndexedMinPQ {
private:
    std::vector<std::pair<int, int>> heap; // (value, index)
    std::unordered_map<int, int> indexMap; // index -> position in heap

    void swapNodes(int i, int j) {
        std::swap(heap[i], heap[j]);
        indexMap[heap[i].second] = i;
        indexMap[heap[j].second] = j;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[i].first >= heap[parent].first) break;
            swapNodes(i, parent);
            i = parent;
        }
    }

    void heapifyDown(int i) {
        int n = heap.size();
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, smallest = i;
            if (left < n && heap[left].first < heap[smallest].first) smallest = left;
            if (right < n && heap[right].first < heap[smallest].first) smallest = right;
            if (smallest == i) break;
            swapNodes(i, smallest);
            i = smallest;
        }
    }

public:
    bool empty() { return heap.empty(); }

    void insert(int index, int value) {
        if (indexMap.find(index) != indexMap.end()) return; // Already exists
        int pos = heap.size();
        heap.emplace_back(value, index);
        indexMap[index] = pos;
        heapifyUp(pos);
    }

    void decreaseKey(int index, int newValue) {
        if (indexMap.find(index) == indexMap.end()) return;
        int pos = indexMap[index];
        heap[pos].first = newValue;
        heapifyUp(pos);
    }

    std::pair<int, int> extractMin() {
        if (heap.empty()) throw std::runtime_error("Heap is empty");
        auto minElement = heap[0];
        swapNodes(0, heap.size() - 1);
        heap.pop_back();
        indexMap.erase(minElement.second);
        if (!heap.empty()) heapifyDown(0);
        return minElement;
    }

    bool contains(int index) {
        return indexMap.find(index) != indexMap.end();
    }
};