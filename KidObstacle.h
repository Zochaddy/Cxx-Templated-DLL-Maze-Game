/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 KidObstacles.h
 Assignment #2
 Purpose: This file defines the KidObstacle class.
          The KidObstacle class represents easy obstacles for younger players.
          Players can earn candy by answering riddles correctly.
*/

#ifndef KID_OBSTACLE_H
#define KID_OBSTACLE_H

#include "Obstacles.h"
#include <string>
#include <list>
using namespace std;

class KidObstacle : public Obstacle
{
public:
    KidObstacle(); //Default Constructor
    KidObstacle(const char* name, const string& message, int position, const char* decoration, int candy_count); //Parameterized Constructor
    KidObstacle(const KidObstacle& source); //Copy Constructor
    ~KidObstacle(); //Destructor

    // Assignment operator
    KidObstacle& operator=(const KidObstacle& source);

    // Arithmetic
    KidObstacle& operator+=(const KidObstacle& other);

    KidObstacle& operator++(); // Prefix used for candy increases
    KidObstacle operator++(int); // Postfix
    friend KidObstacle operator+(const KidObstacle& obj1, const KidObstacle& obj2);



    // I/O operators 
    friend ostream& operator<<(ostream& out, const KidObstacle& obstacle);
    friend istream& operator>>(istream& in, KidObstacle& obstacle);

    // Relational operators
    friend bool operator<(const KidObstacle& obj1, const KidObstacle& obj2);
    friend bool operator<=(const KidObstacle& obj1, const KidObstacle& obj2);
    friend bool operator>(const KidObstacle& obj1, const KidObstacle& obj2);
    friend bool operator>=(const KidObstacle& obj1, const KidObstacle& obj2);

    // Equality operators
    friend bool operator==(const KidObstacle& obj1, const KidObstacle& obj2);
    friend bool operator!=(const KidObstacle& obj1, const KidObstacle& obj2);

    const list<string>& get_riddles() const;

protected:
    char* prize_name;   //Prize for completion
    int candy_collected; //candy for riddles
    list<string> riddles;
};

#endif
