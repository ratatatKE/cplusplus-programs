/*
    Min heap implementation involves using a custom comparator.
    For that we have to include <functional>

    RULES for min_heap:
    • Rule of pop_heap: Always pair pop_heap(...) with items.pop_back().
    • Rule of push_heap: Always pair items.push_back(...) with push_heap(...).
    • Rule of Comparators: If you use greater<int>() in make_heap, you must include greater<int>() as the 3rd argument in is_heap, push_heap, pop_heap, and sort_heap.
        If you omit it in even one place, C++ defaults back to < (Max-Heap) and corrupts your data order.

*/

#include <iostream>
#include <queue>
#include <vector>
#include <functional> // for greater<int>
#include <algorithm>  // REQUIRED for make_heap, push_heap, pop_heap, is_heap, sort_heap

using namespace std;

int main()
{
    // 1. MIN_HEAP using priority_queue
    priority_queue<int, vector<int>, greater<int>> minheap;

    int arr[] = {40, 10, 50, 20, 30};
    int len(sizeof(arr) / sizeof(arr[0]));

    for (int i = 0; i < len; i++)
    {
        minheap.push(arr[i]);
        cout << "pushed " << arr[i] << endl;
    }

    // Remove the smallest element
    minheap.pop();

    cout << "After pop, top: " << minheap.top() << '\n';

    // Traverse heap by repeatedly removing its top
    cout << "Heap elements: ";

    while (!minheap.empty())
    {
        cout << minheap.top() << " ";
        minheap.pop();
    }

    cout <<endl<<"----------------------------------------------------------"<<endl<< "End of Example 1. Using Priority Queue" 
    <<endl<<"Next Example uses make_heap() to heapify"<< endl<<"----------------------------------------------------------"<<endl;

    // 2. MIN_HEAP using vector + <algorithm> heap functions
    // we can also make heap using heapify equivalent i.e. make_heap in C++;
    vector<int> items = {400, 100, 500, 200, 310};

    // Check whether it is a heap already before make_heap
    cout << endl
         << "Is heap initialy? " << boolalpha << is_heap(items.begin(), items.end(), greater<int>()) << endl; // prints false

    // Build a MIN-HEAP, you must pass greater<int>() here and to all subsequent calls. Not passing it makes it a MAX_HEAP
    make_heap(items.begin(), items.end(), greater<int>()); // items becomes a new max heap i.e. the default

    // Check if it is heap after make_heap
    cout << endl
         << "Is heap initialy? " << boolalpha << is_heap(items.begin(), items.end(), greater<int>()) << endl; // prints true

    // Add new elemement to the mean heap.
    items.push_back(50);                                   // Step A: Add to vector
    push_heap(items.begin(), items.end(), greater<int>()); // Step B: Restore heap order in the vector
    cout << "New top after pushing 50=" << items.front() << endl;

    /*
        sort_heap:

        Sorts the min-heap in descending order while destrying the heap propert.
        Note: For a min-heap, sort_heap sorts descending (500->50->10)
        for a max-heap, sort_heap sorts ascending
    */

    vector<int> cp_items = items; // Make a copy so that we don't destroy the `items` heap
    sort_heap(cp_items.begin(), cp_items.end(), greater<int>());

    // print
    cout << "After sort_heap(DESC): ";
    for (int x : cp_items)
        cout << x << " ";
    cout << endl;
    // is copy still a heap?
    cout << endl
         << "Is copy still a heap?" << is_heap(cp_items.begin(), cp_items.end(), greater<int>()) << endl;

    /*
        pop_heap
        Traverse heap by repeatedly removing its top(ASC order for min_heap)
    */
    cout << endl
         << "Popping min-heap elements(ASC): ";
    while (!items.empty())
    {
        cout << items.front() << " ";
        pop_heap(items.begin(), items.end(), greater<int>()); // moves min element to the back maintaining min_heap property
        items.pop_back();                                     // actually remove the popped item
    }
    cout << endl;

    return 0;
}

/*
Output:
    pushed 40
    pushed 10
    pushed 50
    pushed 20
    pushed 30
    After pop, top: 20
    Heap elements: 20 30 40 50 
    ----------------------------------------------------------
    End of Example 1. Using Priority Queue
    Next Example uses make_heap() to heapify
    ----------------------------------------------------------

    Is heap initialy? false

    Is heap initialy? true
    New top after pushing 50=50
    After sort_heap(DESC): 500 400 310 200 100 50 

    Is copy still a heap?false

    Popping min-heap elements(ASC): 50 100 200 310 400 500 

*/
