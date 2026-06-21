// avg O(1)
// worse O(n)
// dictionary = generic way to map keys to values
// hash table = implementation of a dictionary using a hash function

#include <iostream>
#include<fstream>
#include <vector>
#include <cmath>
#include <chrono>
#include <iomanip>
using namespace std;

ifstream inputFile;
ofstream outputFile;

// Linked List Implementation
struct Node{
long long key;
string value;
Node* next;
};

class LinkedList {

private: Node* firstNode;

public:
LinkedList() { firstNode = nullptr; }

void insertAtFront(long long key, string value){

    Node* newNode = new Node();
    newNode->key = key;
    newNode->value = value;
    newNode->next = firstNode;
    firstNode = newNode;
}

void insertAtEnd(long long key, string value){

    Node* newNode = new Node();
    newNode->key = key;
    newNode->value = value;
    newNode->next = NULL;
    if(firstNode == nullptr){
        firstNode = newNode;
        return;
    }
    Node* lastNode = firstNode;
    while(lastNode->next != NULL) {
        lastNode = lastNode->next;
    }

    lastNode->next = newNode;
}

bool isListEmpty(){
return firstNode == NULL;
}


bool findTarget(long long target){
    bool found = false;
    Node* ptr = firstNode;
    while (ptr != nullptr && !found) {
      if (ptr->key == target) {
        found = true;
      }
      else
        ptr = ptr->next;
    }
    return found;
}

long long listSize (){
long long size = 0;
 if(firstNode == nullptr) return size ;
 else {  
    Node* lastNode = firstNode;
    size = 1;
    while(lastNode->next != NULL) {
        lastNode = lastNode->next;
        size++;
    }
return size;
}
}

long long getFirstKey(){
long long firstKey;
    if(firstNode != nullptr){
      return firstNode->key;
    }
    return -1;
}
};

// Hash Table Implementation
class HashTable {  
vector <LinkedList> table;           
long long numOfBuckets;

public:
HashTable(long long totalBuckets ) {
    this->numOfBuckets = totalBuckets;
    table.resize(numOfBuckets);
}
void insert(long long key, string value){
table[hashFunc(key)].insertAtFront(key,value);
};

bool findTarget(long long key){
long long bucketIndex = hashFunc(key);
return table[bucketIndex].findTarget(key);
};

long long hashFunc(long long key){
return key % table.size();
}

long long bestCaseTarget(long long totalBuckets){
    for(int i = 0; i<totalBuckets; i++){
    if(table[i].listSize() == 1) return table[i].getFirstKey();
    }
return -1; 
}
};
bool isPrime(long long num){
if(num > 1){
    for(long long i = 2 ; i <= sqrt(num) ; i++){
    if (num % i == 0) return false;
}
return true;
}
return false;
}

long long BiggerPrime(long long numOfElements) {
long long biggerPrime = numOfElements * 1.3;
while(!isPrime(biggerPrime)){
    biggerPrime++;
}
return biggerPrime;


}

int main() {
   // num of buckets =  1.3 times the number of keys to be inserted then we take this number and find a prime number bigger than it
  long long n = 1000; // number of elements in dataset
  HashTable hashTable(BiggerPrime(n));
  string fileLine;
  long long target = 1000000197;
  double x = 0,y = 0,z = 0;
  long long keyToStore;
  string valueToStore;
    double cpu_time_used;

  //Open Dataset file
  inputFile.open("dataset.csv");
//   inputFile.open("dataset_" + to_string(n) +".csv");
  //Open Output file
  outputFile.open("hash_table_search_ " + to_string(n) + ".txt");

  while (getline (inputFile, fileLine)) {
  outputFile << fileLine << endl;
  keyToStore = stoll(fileLine.substr(0,10));
  valueToStore = fileLine.substr(11,15);
  hashTable.insert(keyToStore,valueToStore);
  }

    inputFile.clear();
    inputFile.seekg(0);
// Average Case Timing
    auto start = chrono::steady_clock::now();

    while (getline (inputFile, fileLine)) {
        keyToStore = stoll(fileLine.substr(0,10));
        hashTable.findTarget(keyToStore);
    }
    auto end = chrono::steady_clock::now(); 

    chrono::duration<double> duration = end - start; 

    y = duration.count();
    //Best Case Timing
        auto startt = chrono::steady_clock::now();
        long long bestKey = hashTable.bestCaseTarget(n);
        for(int i= 0; i < n; i++){
               hashTable.findTarget(bestKey);
            }
    auto endd = chrono::steady_clock::now(); 

    chrono::duration<double> durationn = endd - startt; 
    
    x = durationn.count();

    // Worse Case Timing
    outputFile << "Best case time: " << fixed << setprecision(10) << x  << " seconds" << endl;
    outputFile << "Average case time: " << y << " seconds" << endl;
    outputFile << "Worst case time: " << z << " seconds" << endl;

  return 0;
}