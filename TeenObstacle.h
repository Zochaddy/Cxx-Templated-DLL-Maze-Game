/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 TeenObstacles.h
 Assignment #2
 Purpose: This file defines the TeenObstacle class.
          The TeenObstacle class represents moderate difficulty obstacles that include
          spooky sounds, and penalties.
*/

#ifndef TEEN_OBSTACLE_H
#define TEEN_OBSTACLE_H

#include "Obstacles.h"
#include <string>
#include <list>
using namespace std;

class TeenObstacle : public Obstacle
{
public:
    TeenObstacle(); //Constructor
    TeenObstacle(const char* name, const string& message,int position, const string& sound, int penalty_steps);//Parameterized Constructor

    // Arithmetic
    TeenObstacle& operator+=(const TeenObstacle& other);
    TeenObstacle& operator--(); // Prefix both used for penalty steps 
    TeenObstacle operator--(int); // Postfix
    friend TeenObstacle operator+(const TeenObstacle& obj1, const TeenObstacle& obj2);

    // I/O operators
    friend ostream& operator<<(ostream& out, const TeenObstacle& obstacle);
    friend istream& operator>>(istream& in, TeenObstacle& obstacle);

    // Relational operators
    friend bool operator<(const TeenObstacle& obj1, const TeenObstacle& obj2);
    friend bool operator<=(const TeenObstacle& obj1, const TeenObstacle& obj2);
    friend bool operator>(const TeenObstacle& obj1, const TeenObstacle& obj2);
    friend bool operator>=(const TeenObstacle& obj1, const TeenObstacle& obj2);

    // Equality operators
    friend bool operator==(const TeenObstacle& obj1, const TeenObstacle& obj2);
    friend bool operator!=(const TeenObstacle& obj1, const TeenObstacle& obj2);

protected:
    string scary_sound; // Sound effect
    int penalty_steps;  // Steps backward if wrong route (random 1-5)
};

#endif
