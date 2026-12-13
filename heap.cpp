const int CAP = 5000;   // max entries. Dijkstra adds at most one entry per edge.

struct HeapNode {
    int node;   // router number
    int dist;   // distance used as the priority (smaller = served first)
};

struct MinHeap {
    HeapNode data[CAP];
    int size;
};

void heapInit(MinHeap &h) {
    h.size = 0;
}

bool heapIsEmpty(const MinHeap &h) {
    return h.size == 0;
}

// Add a node, then bubble it UP until its parent is not larger.
// Returns false if the heap is full.
bool heapInsert(MinHeap &h, int node, int dist) {
    if (h.size >= CAP) {
        return false;
    }
    int i = h.size;
    h.size++;
    h.data[i].node = node;
    h.data[i].dist = dist;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h.data[parent].dist <= h.data[i].dist) {
            break;                              // order is correct
        }
        HeapNode temp = h.data[parent];         // swap with parent
        h.data[parent] = h.data[i];
        h.data[i] = temp;
        i = parent;
    }
    return true;
}

// Remove and return the smallest entry. Call heapIsEmpty first.
HeapNode heapExtractMin(MinHeap &h) {
    HeapNode smallest = h.data[0];

    h.size--;
    if (h.size > 0) {
        h.data[0] = h.data[h.size];             // move the last entry to the top

        int i = 0;                              // bubble it DOWN
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallestIdx = i;

            if (left < h.size && h.data[left].dist < h.data[smallestIdx].dist) {
                smallestIdx = left;
            }
            if (right < h.size && h.data[right].dist < h.data[smallestIdx].dist) {
                smallestIdx = right;
            }
            if (smallestIdx == i) {
                break;                          // order is correct
            }
            HeapNode temp = h.data[i];
            h.data[i] = h.data[smallestIdx];
            h.data[smallestIdx] = temp;
            i = smallestIdx;
        }
    }
    return smallest;
}
