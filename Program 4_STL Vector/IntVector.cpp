#include <iostream>
#include <cmath>
#include <stdexcept>
using namespace std;

#include "IntVector.h"

IntVector::IntVector(){
    _size = 0;
    _capacity = 0;
    _data = nullptr;
}

IntVector:: IntVector(unsigned int capacity, int value){
    // This part is fine
    int valueInt;
    if(capacity <= 0){
        _capacity = 0;
        _size = 0;
    }
    else{
        _capacity = capacity;
        _size = capacity;
    }

    valueInt = value;

    // creating the dynamically allocated array
    if(capacity > 0){
        _data = new int[capacity];
    }
    

    // This will help populate the array
    for(unsigned int i = 0; i < _size; i++){
        _data[i] = valueInt;
    }
}

// Destructor
IntVector::~IntVector(){
    delete [] _data;
    _data = nullptr;
}

// void IntVector::display() const{
//     for(int i = 0; i < _size; i++){
//         cout << i << ": " << _data[i] << endl;
//     }
//     cout << endl;
// }

// Function returns the current size (not the capacity) of the IntVector object, which is the values stored in the _size member
unsigned IntVector::size() const{
    return _size;
}

// This function returns the current capacity (not the size) of the IntVector object, which is the value stored in the _capacity member 
unsigned IntVector::capacity() const{
    return _capacity;
}

// Returns whether the IntVector is emmpty (_size is 0)
bool IntVector::empty() const{
    if(_size == 0){
        return true;
    }
    else{
        return false;
    }
}

const int& IntVector::at(unsigned index) const{
    if(index >= _size){
        throw out_of_range("IntVector::at_range_check");
    }
    else{
        return _data[index];
    }
}

const int& IntVector::front() const{
    if(_size <= 0){
        throw out_of_range("IntVector::at_range_check");
    }
    return _data[0];
}

const int& IntVector::back() const{
    if(_size <= 0){
        throw out_of_range("IntVector::at_range_check");
    }
    return _data[_size - 1];
}

int& IntVector::at(unsigned index){
    if(index >= _size){
        throw out_of_range("IntVector::at_range_check");
        return _data[0];
    }
    else{
        return _data[index];
    }
}

int& IntVector::front(){
    if(_size <= 0){
        throw out_of_range("IntVector::at_range_check");
    }
    return _data[0];
}

int& IntVector::back(){
    if(_size <= 0){
        throw out_of_range("IntVector::at_range_check");
    }
    return _data[_size - 1];
}

void IntVector::clear(){
    _size = 0;
}

// WORKS
void IntVector::pop_back(){
    _size--;
}

// push_back works
/*
the error is this. if we don't increase the size at the start, then the capacity 
will never get expanded properly.
if we increase the size at the end, the capacity stays the same, even though it should have been expanded

This is probably the error for the other functions too, because we do not check the size
correclty, and therefore we do not expand properly.
the expand function works tho.
*/
void IntVector::push_back(int value){
    //_size++;
    if(_size >= _capacity){
        expand();
    }
    _data[_size] = value;
    _size++;
}

// function removes the value at position index and shifts all of the values at positions greater
// than index to the left by one (to the element right before its current position)
// size decreased by 1
// throw out of range if the index is too large, prolly larger than size

void IntVector::erase(unsigned index){
    if(index >= _size){
        throw out_of_range("IntVector::erase_range_check");
    }
    else{
        for(unsigned int i = index; i < _size - 1; ++i){
            _data[i] = _data[i + 1];
        }
        _size--;
    }
}

// TO-DO: REWRITE INSERT FUNCTION FOR LOOP BECAUSE IT IS SCUFFE WHEN WE HAVE insert statements back to back to back, the vector gets messed up
// LOOK AT THE PSUEDO CODE

void IntVector::insert(unsigned index, int value){
    // copies value to element at position. items at that position nd higher are shifted over to make room
    // vector size increments
    if(_size == _capacity){
            expand();
    }
    if(index > _size){
        throw out_of_range("IntVector::insert_range_check");
    }
    else{
        _size++;
        for(unsigned int i = index +  1; i < _size; i++){
            _data[i] = _data[i - 1];
        }
        _data[index] = value;
        //_size++;
    }
}

// Function resizes the vector to contain size elements
/*
   if size < _size, set _size = size
   if size > _size, assign the rest of the elements to the value given in the parameter.
   if size > _capacity, use the expand() function. then we can add the for loop where we add the value at the end.
*/
void IntVector::resize(unsigned size, int value){
    if(size < _size){
        _size = size;
    }
    else if(size > _size){
        if(size > _capacity){
            if(_capacity * 2 > (_capacity + (size - _capacity))){
                expand();
            } 
            else{
                expand(size - _capacity);
            }
        }
        for(unsigned int i = _size; i < size; i++){
            _data[i] = value;
        }
        _size = size;
    }
}

/*
    Assigns new content to the vector object, dropping all the elements contained in the vector before the call and replacing them by those specified by the parameters. The new value
    of size will be n and all values stored in vector will have the value of the 2nd parameter.
    If the new value of size will be larger than capacity, 
*/
void IntVector::assign(unsigned n, int value){
    resize(n);
    for(unsigned int i = 0; i < _size; i++){
        _data[i] = value;
    }
}

// GOTTA CHECK ON THESE FUNCITONS
void IntVector::expand(){
    if(_capacity == 0){
        _capacity = 1;
    }
    else{
        _capacity *= 2;
    }
    int* newarray = new int[_capacity];
    for(unsigned int i = 0; i < _size; i++){
        newarray[i] = _data[i];
    }
    delete[] _data;
    _data = newarray;
}

/*
function will expand the capacity of the vector by the amount passed in. this function
should reallocate memory for the dynamically allocated array and update the value of capacity
make sure you dont create a memory leak
*/
// GOTTA CHECK ON THESE FUNCTIONS
void IntVector::expand(unsigned amount){
    _capacity += amount;
    int* newarray = new int[_capacity];
    for(unsigned int i = 0; i < _size; i++){
        newarray[i] = _data[i];
    }
    delete[] _data;
    _data = newarray;
}

/*
This function requests that the capacity be set to n at minimum.
This informs teh vector of a planned increase in size
FUNCTION SHOULD NOT DO ANYTHING WITH SIZE. 
if n > capacity, capacity should be set to n
*/
void IntVector::reserve(unsigned n){
    if(n > _capacity){
        _capacity = n;
    }
}

