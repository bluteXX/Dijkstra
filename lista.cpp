#include <iostream>

struct Node {
    int czas;
    int x, y;
};

class Kopiec {
private:
    Node* heap;
    int size;
    int capacity;

    void swap(Node &a, Node &b) {
        Node temp = a;
        a = b;
        b = temp;
    }

    void upheap(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (heap[idx].czas < heap[parent].czas) {
                swap(heap[idx], heap[parent]);
                idx = parent;
            } else break;
        }
    }

    void downheap(int idx) {
        while (2 * idx + 1 < size) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if (left < size && heap[left].czas < heap[smallest].czas) {
                smallest = left;
            }
            if (right < size && heap[right].czas < heap[smallest].czas) {
                smallest = right;
            }

            if (smallest != idx) {
                swap(heap[idx], heap[smallest]);
                idx = smallest;
            } else break;
        }
    }

    void resize() {
        capacity *= 2;
        Node* newHeap = new Node[capacity];
        for (int i = 0; i < size; ++i)
            newHeap[i] = heap[i];
        delete[] heap;
        heap = newHeap;
    }

public:
    Kopiec() : size(0), capacity(16) {
        heap = new Node[capacity];
    }

    ~Kopiec() {
        delete[] heap;
    }

    void push(int czas, int x, int y) {
        if (size == capacity)
            resize();
        heap[size++] = {czas, x, y};
        upheap(size - 1);
    }

    bool empty() const {
        return size == 0;
    }

    void pop_min(int &czas, int &x, int &y) {
        if (empty()) {
            czas = -1; x = -1; y = -1;
            return;
        }
        czas = heap[0].czas;
        x = heap[0].x;
        y = heap[0].y;
        heap[0] = heap[--size];
        downheap(0);
    }
};