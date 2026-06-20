// avg O(1)
// worse O(n)
// dictionary = generic way to map keys to values
// hash table = implementation of a dictionary using a hash function


#include <iostream>
#include<fstream>
using namespace std;

ifstream inputFile;
ofstream outputFile;

// Linked List Implementation
struct Node{
int key;
string value;
Node* next;
};

class LinkedList {

private: Node* firstNode;

public:
LinkedList() { firstNode = nullptr; }

void insertAtFront(int key, string value){

    Node* newNode = new Node();
    newNode->key = key;
    newNode->value = value;
    newNode->next = firstNode;
    firstNode = newNode;
}

void insertAtEnd(int key, string value){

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


bool findTarget(int target){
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
};

struct hashTable {  
    //vector <LinkedList>;           
} ; 

void insert(int key){

};

void findTarget(int key){

};

int hashFunc(int key){

//return key % hashTable.size();
}


int main() {
  cout << "Hello World!";

  string out;
  inputFile.open("temp_dataset.csv");
  outputFile.open("hash_table_search_sorted 1000000.txt");

  while (getline (inputFile, out)) {
  // Output the text from the file
  outputFile << out << endl;
}
  return 0;
}