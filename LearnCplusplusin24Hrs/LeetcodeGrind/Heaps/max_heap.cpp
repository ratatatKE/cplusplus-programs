/*
    The default heap implementation in C++ uses priority_queue from <queue>
*/
#include <iostream>
#include <queue>

using namespace std;

int main()
{
    // MAX_HEAP
    priority_queue<int> maxheap;

    // insert elements
    maxheap.push(40);
    maxheap.push(10);
    maxheap.push(50);
    maxheap.push(20);
    maxheap.push(30);

    // inspect the largest element
    cout << "Top: " << maxheap.top() << endl;

    // number of elements
    cout << "Size: " << maxheap.size() << endl;

    // check whether heap is empty
    cout << "Is heap empty?: " << maxheap.empty() << endl;

    // remove the largest element
    maxheap.pop();

    cout << "After pop, top=" << maxheap.top() << endl;

    // Traverse heap by repeatedly removing its top and hence sorting from LARGE to SMALL i.e. DESC
    cout << "Heap elements: ";
    while (!maxheap.empty())
    {
        cout << maxheap.top() << " ";
        maxheap.pop();
    }
    cout << endl;

    return 0;
}

/*
Output:

    Top: 50
    Size: 5
    Is heap empty?: 0
    After pop, top=40
    Heap elements: 40 30 20 10 
*/