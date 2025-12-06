/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 AdultObstacles.h
 Assignment #2
 Purpose: This file defines the AdultObstacle class.
          The AdultObstacle class represents high level, dangerous obstacles featuring
          traps, low survival chances, and horror events.
*/

#ifndef ADULT_OBSTACLE_H
#define ADULT_OBSTACLE_H

#include "Obstacles.h"
#include <string>
#include <forward_list>
using namespace std;

class AdultObstacle : public Obstacle
{
public:
    AdultObstacle(); //Default Constructor
    AdultObstacle(const char* name, int position, const string& message, int trap_damage, double survival_chance); //Parameterized constructor

    //I/O operators
    friend ostream& operator<<(ostream& out, const AdultObstacle& obstacle);
    friend istream& operator>>(istream& in, AdultObstacle& obstacle);

    //Arithmetic
    friend AdultObstacle operator-(const AdultObstacle& obj1, const AdultObstacle& obj2);
    AdultObstacle& operator++();//Prefix both for trap damage
    AdultObstacle operator++(int);//Postfix
    AdultObstacle& operator-=(const AdultObstacle& other);

    //Relational operators
    friend bool operator<(const AdultObstacle& obj1, const AdultObstacle& obj2);
    friend bool operator<=(const AdultObstacle& obj1, const AdultObstacle& obj2);
    friend bool operator>(const AdultObstacle& obj1, const AdultObstacle& obj2);
    friend bool operator>=(const AdultObstacle& obj1, const AdultObstacle& obj2);

    //Equality operators
    friend bool operator==(const AdultObstacle& obj1, const AdultObstacle& obj2);
    friend bool operator!=(const AdultObstacle& obj1, const AdultObstacle& obj2);

protected:
    int trap_damage; //Sets you back
    double survival_chance; // Probability to survive trap
};

#endif
