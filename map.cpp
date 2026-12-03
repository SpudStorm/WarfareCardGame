//============================================================================
// Name        : map.cpp
// Author      : Bill Nguyen
// Version     : 
// Copyright   :
// Description : Implementation for map class
//============================================================================

#include "Headers/map.h"

using namespace std;

// Default Constructor
map::map(){
}

// Destructor
map::~map(){

}

// return the square of the given index
square* map::getSector(int index){
    if (index < 0 || index > 8){
        return nullptr;
    }

    return &sector[index];
}
