#include <iostream>

using namespace std;

#include "IntVector.h"

int main(){
    IntVector object1(10, 2);
    
    //object1.display();
    cout << "Size: " << object1.size() << endl;
    cout << "Capacity: " << object1.capacity() << endl;
    cout << "Empty: " << object1.empty() << " (should be false) "<< endl;
    cout << "Object1.at(0): " << object1.at(0) << endl;
    cout << "Front: " << object1.front() << endl;
    cout << "Back: " << object1.back() << endl;
    object1.push_back(5);
    //object1.display();
    object1.insert(5, 10);
    //cout << "Capacity: " << object1.capacity() << endl;






    // IntVector object2;
    // IntVector object3(4);


    

    // object1.insert(2, 3);
    

    

    // cout << "Size: " << object2.size() << endl;
    // cout << "Capacity: " << object2.capacity() << endl;
    // cout << "Empty: " << object2.empty() << " (should be false) "<< endl;
    //cout << "Object1.at(0): " << object2.at(0) << endl;
    // cout << "Front: " << object2.front() << endl;
    // cout << "Back: " << object2.back() << endl;

    // cout << "Size: " << object3.size() << endl;
    // cout << "Capacity: " << object3.capacity() << endl;
    // cout << "Empty: " << object3.empty() << " (should be false) "<< endl;
    // cout << "Object1.at(0): " << object3.at(0) << endl;
    // cout << "Front: " << object3.front() << endl;
    // cout << "Back: " << object3.back() << endl;

    return 0;
}