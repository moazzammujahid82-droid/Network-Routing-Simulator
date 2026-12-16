#ifndef HEAP_CPP
#define HEAP_CPP

const int CAP = 5000;   
struct HeapNode {
    int node;   
    int dist;   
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
            break;                            
        }
        HeapNode temp = h.data[parent];         
        h.data[parent] = h.data[i];
        h.data[i] = temp;
        i = parent;
    }
    return true;
}

HeapNode heapExtractMin(MinHeap &h) {
    
    HeapNode smallest = h.data[0];

    h.size--;
    if (h.size > 0) {
        h.data[0] = h.data[h.size];             

        int i = 0;                              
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
                break;                          
            }
            HeapNode temp = h.data[i];
            h.data[i] = h.data[smallestIdx];
            h.data[smallestIdx] = temp;
            i = smallestIdx;
        }
    }
    return smallest;
}

#endif