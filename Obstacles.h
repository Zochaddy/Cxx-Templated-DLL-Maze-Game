/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 Obstacles.h
 Assignment #2
 Purpose: Base class for all obstacle types in the haunted maze game.
          Stores general data like name, secret message, and position.
*/

#ifndef OBSTACLES_H
#define OBSTACLES_H

#include <iostream>
#include <string>
using namespace std;


// Base class for all obstacle types in the haunted house maze
class Obstacle 
{
public:
    Obstacle(); //Default Cosntructor
    Obstacle(const char* name, const string& message, int position); //Parameterized constructor
    Obstacle(const Obstacle& source); //Copy Constructor
    ~Obstacle();//Destructor

    // Assignment operator
    Obstacle& operator=(const Obstacle& source);

    //Arithmetic
    Obstacle& operator+=(const Obstacle& other);
    friend Obstacle operator+(const Obstacle& obj1, const Obstacle& obj2);


    // I/O operators
    friend ostream& operator<<(ostream& out, const Obstacle& obstacle);
    friend istream& operator>>(istream& in, Obstacle& obstacle);

    // Relational operators
    friend bool operator<(const Obstacle& obj1, const Obstacle& obj2);
    friend bool operator<=(const Obstacle& obj1, const Obstacle& obj2);
    friend bool operator>(const Obstacle& obj1, const Obstacle& obj2);
    friend bool operator>=(const Obstacle& obj1, const Obstacle& obj2);

    // Equality operators
    friend bool operator==(const Obstacle& obj1, const Obstacle& obj2);
    friend bool operator!=(const Obstacle& obj1, const Obstacle& obj2);

protected:
    char* obstacle_name;
    string secret_message;
    int position;
};

#endif
