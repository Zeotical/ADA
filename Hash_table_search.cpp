// avg O(1)
// worse O(n)
// dictionary = generic way to map keys to values
// hash table = implementation of a dictionary using a hash function

#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <emmintrin.h>
using namespace std;

ifstream inputFile;
ofstream outputFile;

// Linked List Implementation
struct Node
{
    long long key;
    string value;
    Node *next;
};

class LinkedList
{

private:
    Node *firstNode;

public:
    LinkedList() { firstNode = nullptr; }
    ~LinkedList() {
    Node* current = firstNode;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}

    void insertAtFront(long long key, string value)
    {

        Node *newNode = new Node();
        newNode->key = key;
        newNode->value = value;
        newNode->next = firstNode;
        firstNode = newNode;
    }

    void insertAtEnd(long long key, string value)
    {

        Node *newNode = new Node();
        newNode->key = key;
        newNode->value = value;
        newNode->next = NULL;
        if (firstNode == nullptr)
        {
            firstNode = newNode;
            return;
        }
        Node *lastNode = firstNode;
        while (lastNode->next != NULL)
        {
            lastNode = lastNode->next;
        }

        lastNode->next = newNode;
    }

    bool isListEmpty()
    {
        return firstNode == NULL;
    }

    bool findTarget(long long target)
    {
        bool found = false;
        Node *ptr = firstNode;
        while (ptr != nullptr && !found)
        {
            if (ptr->key == target)
            {
                found = true;
            }
            else
                ptr = ptr->next;
        }
        return found;
    }

    long long listSize()
    {
        long long size = 0;
        if (firstNode == nullptr)
            return size;
        else
        {
            Node *lastNode = firstNode;
            size = 1;
            while (lastNode->next != NULL)
            {
                lastNode = lastNode->next;
                size++;
            }
            return size;
        }
    }

    long long getFirstKey()
    {
        if (firstNode != nullptr)
        {
            return firstNode->key;
        }
        return -1;
    }

    long long getLastKey()
    {
        long long lastKey;
        if (firstNode == nullptr) return -1;
        Node *lastNode = firstNode;
        while (lastNode->next != NULL)
            {
                lastNode = lastNode->next;
            }
        return lastNode->key;
    }

    Node* getHead() {
        return firstNode;
    }
};

// Hash Table Implementation
class HashTable
{
    vector<LinkedList> table;
    long long numOfBuckets;

public:
    HashTable(long long totalBuckets)
    {
        this->numOfBuckets = totalBuckets;
        table.resize(numOfBuckets);
    }
    void insert(long long key, string value)
    {
        table[hashFunc(key)].insertAtFront(key, value);
    };

    bool findTarget(long long key)
    {
        long long bucketIndex = hashFunc(key);
        return table[bucketIndex].findTarget(key);
    };

    long long hashFunc(long long key)
    {
        return key % table.size();
    }

    long long bestCaseTarget()
    {
                long long shortestListSize = 999999999;
                long long  bestBucket = -1;

        for (int i = 0; i < table.size(); i++)
        {
            //long long currentSize = table[i].listSize();
            // if (currentSize == 1)
            //     return table[i].getFirstKey();
            // else if(currentSize < shortestListSize && currentSize!= 0) {
            //     shortestListSize = currentSize;
            //     bestBucket = i;
            // }

            if (table[i].listSize() > 0) 
        {
            return table[i].getFirstKey(); 
        }
        }
        //   if (bestBucket != -1) {
        // return table[bestBucket].getFirstKey();}
        return -1;
    }

    long long worstCaseTarget()
    {
        long long longestListSize = 0;
        long long bucketNum = -1;
        for (int i = 0; i < table.size(); i++)
        
        {
            long long currentListSize = table[i].listSize();
            if (currentListSize > longestListSize){
            longestListSize = currentListSize;
            bucketNum = i; 
        }
        }
        if (bucketNum == -1) return -1;
        return table[bucketNum].getLastKey() ;
    }

    long long getHashedKey(long long key){

        return hashFunc(key);
    }


    LinkedList& getListInBucket(long long index){

        return table[index];
    }
};
bool isPrime(long long num)
{
    if (num > 1)
    {
        for (long long i = 2; i <= sqrt(num); i++)
        {
            if (num % i == 0)
                return false;
        }
        return true;
    }
    return false;
}

long long BiggerPrime(long long numOfElements)
{
    long long biggerPrime = numOfElements * 1.3;
    while (!isPrime(biggerPrime))
    {
        biggerPrime++;
    }
    return biggerPrime;
}

//Once one search is done the cpu caches everything so subsequent searches would be faster to return it to a "cold" state we need to flush
void flushKeyFromCache(long long key, HashTable& ht) {
    long long bucketIndex = ht.getHashedKey(key);
    
    LinkedList& list = ht.getListInBucket(bucketIndex);

        _mm_clflush(&list);
    
    Node* current = list.getHead();
    while (current != nullptr) {
        _mm_clflush(current); // Flushes the node structure (key, value, next pointer)
        current = current->next;
    }
}
int main()
{
    // num of buckets =  1.3 times the number of keys to be inserted then we take this number and find a prime number bigger than it
    long long n = 10000000; // number of elements in dataset
    HashTable hashTable(BiggerPrime(n));
    string fileLine;
    double x = 0, y = 0, z = 0;
    long long keyToStore;
    string valueToStore;
vector <long long> keyVector;
// cout << "Enter number of elements in dataset: ";
// cin >> n;
    // Open Dataset file
    inputFile.open("dataset_" + to_string(n) +".csv");
    // Open Output file
    outputFile.open("hash_table_search_ " + to_string(n) + ".txt");

    while (getline(inputFile, fileLine))
    {
        keyToStore = stoll(fileLine.substr(0, 10));
        valueToStore = fileLine.substr(11, 15);
        hashTable.insert(keyToStore, valueToStore);
        keyVector.push_back(keyToStore);
    }

    // Best Case Timing
        long long bestKey = hashTable.bestCaseTarget();
    auto bestTimeStart = chrono::steady_clock::now();
    for (int i = 0; i < n; i++)
    {
        flushKeyFromCache(bestKey, hashTable);
        hashTable.findTarget(bestKey);
    }
    auto bestTimeEnd = chrono::steady_clock::now();

    chrono::duration<double> bestDuration = bestTimeEnd - bestTimeStart;

    x = bestDuration.count();
    
    // Average Case Timing
    auto start = chrono::steady_clock::now();

    for(auto key: keyVector){
        hashTable.findTarget(key);
    }
    auto end = chrono::steady_clock::now();

    chrono::duration<double> duration = end - start;

    y = duration.count();



    // Worse Case Timing
    long long worstKey = hashTable.worstCaseTarget();
    auto worstTimeStart = chrono::steady_clock::now();
    for (int i = 0; i < n; i++)
    {flushKeyFromCache(worstKey, hashTable);
        hashTable.findTarget(worstKey);

    }
    auto worstTimeEnd = chrono::steady_clock::now();

    chrono::duration<double> worstDuration = worstTimeEnd - worstTimeStart;

    z = worstDuration.count();

    // Total time for n searches in each case
    outputFile << "Best case time: " << fixed << setprecision(10) << x << " seconds" << endl;
    outputFile << "Average case time: " << fixed << setprecision(10) <<  y << " seconds" << endl;
    outputFile << "Worst case time: " << fixed << setprecision(10) << z << " seconds" << endl;

    cout << "Best case time:     " << fixed << setprecision(10) << x << " seconds" << endl;
    cout << "Average case time: " << fixed << setprecision(10) << y<< " seconds" << endl;
    cout << "Worst case time: " << fixed << setprecision(10) << z  << " seconds" << endl;

    return 0;
}