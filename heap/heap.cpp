// Heap is a data strucutre which is of two type : min-heap , max-heap 
// heap is binary tree data structure 
// if index i is parent , then left child is at index 2 * i + 1 and  right child is at index 2 * i + 2
// for index i the parent is at floor((i - 1) / 2)

// heap property :
// max-heap : parent is greater than its children 
// min-heap : parent is smaller than its chidlren 

// for a min heap 
// getting minimum element = O(1) , insert and remove is log(n) , building a heap is O(n)

// we call a method heapify , we assume that sub  halfs are sorted 
// we check for smaller value in left and right node 
// get the smallest value and heapify the next node 
// if the current node is smallest , we dont call further heapify as the property should be satisfied 

#include <bits/stdc++.h>

using namespace std;

class MinHeap{
    public:
    vector<int> heap;
    int capacity;
    int currSize;
    MinHeap(int n){
        this->capacity = n;
        this->currSize = 0;
    }

    int getRight(int i){
        int rightIdx = 2 * i + 2;
        return rightIdx < this->currSize ? rightIdx : -1;
    }

    int getLeft(int i){
        int leftIdx = 2 * i + 1;
        return leftIdx < this->currSize ? leftIdx : -1;
    }

    void Heapify(int i){
        int l = getLeft(i);
        int r = getRight(i);
        int smallest = i;

        if(l != -1 && heap[l] < heap[smallest]){
            smallest = l;
        }
        if(r != -1 && heap[r] < heap[smallest]){
            smallest = r;
        }
        if(smallest != i){
            swap(heap[i] , heap[smallest]);
            Heapify(smallest);
        }
    }

    bool add(int num){
        if(this->capacity == this->currSize){
            return 0;
        }

        this->currSize++;
        heap.push_back(num);
        int idx = currSize - 1;

        while(idx > 0 && heap[(idx - 1) / 2] > heap[idx]){
            swap(heap[(idx - 1) / 2] , heap[idx]);
            idx = (idx - 1) / 2;
        }   
        
        return 1;
    }

    int getMin(){
        if(this->currSize == 0) return INT_MAX;
        return heap[0];
    }


    int popMin(){
        if(this->currSize == 0) return INT_MAX; 
        int root = heap[0];
        swap(heap[0] , heap[this->currSize - 1]);
        heap.pop_back();
        this->currSize--;

        if(currSize) Heapify(0);

        return root;
    }   

    int getSize(){
        return this->currSize;
    }

};


int main(){
    MinHeap hp(10);
    for(int i = 10 ; i >= 0 ; i--){
        hp.add(i);
    }

    while(hp.getSize()){
        cout << hp.getMin() << endl;
        hp.popMin();
    }
}