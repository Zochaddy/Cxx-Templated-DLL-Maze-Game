/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 Obstacle.cpp
 Assignment #2
 Purpose: Implementation file for the Obstacle base class.
*/

#include "Obstacles.h"
#include "Exceptions.h"
#include <iostream>
#include <cstring>

using namespace std;

/*
 Function: Default Constructor
 Purpose: Initialize an Obstacle with default values
 Input: None
 Output: An Obstacle object with nullptr name, empty message, position 0
 */
Obstacle::Obstacle() : obstacle_name(nullptr), secret_message(""), position(0) {}

/*
 Function: Parameterized Constructor
 Purpose: Initialize an Obstacle with provided values
 Input: name, message, position
 Output: An Obstacle object with the provided data
 */
Obstacle::Obstacle(const char* name, const string& message, int position): obstacle_name(nullptr), secret_message(message), position(position)
{
    if(name)
    {
        obstacle_name = new char[strlen(name)+1];
        strcpy(obstacle_name, name);
    }
}

/*
 Function: Copy Constructor
 Purpose: Create a deep copy of another Obstacle
 Input: source
 Output: A new Obstacle with copied data
 */
Obstacle::Obstacle(const Obstacle& source): obstacle_name(nullptr), secret_message(source.secret_message), position(source.position)
{
    if(source.obstacle_name)
    {
        obstacle_name = new char[strlen(source.obstacle_name)+1];
        strcpy(obstacle_name, source.obstacle_name);
    }
}

/*
 Function: Destructor
 Purpose: Deallocate dynamic memory
 Input: None
 Output: Memory freed for obstacle_name
 */
Obstacle::~Obstacle()
{
    if(obstacle_name)
    {
        delete[] obstacle_name;
        obstacle_name = nullptr;
    }
}

/*
 Function: operator=
 Purpose: Perform deep copy assignment from another Obstacle
 Input: source - the Obstacle to copy from
 Output: Reference to this Obstacle
 */
Obstacle& Obstacle::operator=(const Obstacle& source)
{
    if(this == &source)
    {
        return *this;
    }

    if(obstacle_name)
    {
        delete[] obstacle_name;
        obstacle_name = nullptr;
    }

    if(source.obstacle_name)
    {
        obstacle_name = new char[strlen(source.obstacle_name)+1];
        strcpy(obstacle_name, source.obstacle_name);
    }

    secret_message = source.secret_message;
    position = source.position;

    return *this;
}

/*
 Function: operator+=
 Purpose: Add another Obstacle's position to this one
 Input: other
 Output: Reference to this Obstacle with updated position
 */
Obstacle& Obstacle::operator+=(const Obstacle& other)
{
    position += other.position;
    return *this;
}

/*
 Function: operator+
 Purpose: Add two Obstacles' positions together
 Input: obj1, obj2
 Output: New Obstacle with combined positions
 */
Obstacle operator+(const Obstacle& obj1, const Obstacle& obj2)
{
    Obstacle result = obj1;
    result.position = obj1.position + obj2.position;
    return result;
}

/*
 Function: operator<<
 Purpose: Display an Obstacle's data to output stream
 Input: out, obstacle
 Output: Reference to output stream with Obstacle data
 */
ostream& operator<<(ostream& out, const Obstacle& obstacle)
{
    out << "Obstacle: ";
    if(obstacle.obstacle_name)
    {
        out << obstacle.obstacle_name;
    }
    else
    {
        out << "No Name";
    }
    out << ", Position: " << obstacle.position << ", Message: " << obstacle.secret_message;
    return out;
}

/*
 Function: operator>>
 Purpose: Read Obstacle data from input stream with validation
 Input: in, obstacle
 Output: None, or throws exceptions on invalid input
 */
istream& operator>>(istream& in, Obstacle& obstacle)
{
    cout << "Enter obstacle name: ";
    string temp_name;
    in.ignore(1000, '\n');
    getline(in, temp_name);

    if(temp_name.empty())
    {
        throw InvalidInputException("obstacle_name", "Obstacle name cannot be empty");
    }

    if (obstacle.obstacle_name)
    {
        delete[] obstacle.obstacle_name;
    }

    obstacle.obstacle_name = new char[temp_name.length() + 1];
    strcpy(obstacle.obstacle_name, temp_name.c_str());

    cout << "Enter secret message: ";
    getline(in, obstacle.secret_message);

    cout << "Enter position: ";
    in >> obstacle.position;

    if (in.fail())
    {
        in.clear();
        throw InvalidInputException("position", "Invalid input type for position");
    }

    if (obstacle.position < 0)
    {
        throw InvalidPositionException(obstacle.position, "Position must be non-negative");
    }

    return in;
}

/*
 Function: operator<
 Purpose: Compare two Obstacles by position
 Input: obj1, obj2
 Output: True if obj1's position is less than obj2's position
 */
bool operator<(const Obstacle& obj1, const Obstacle& obj2)
{
    return obj1.position < obj2.position;
}

/*
 Function: operator<=
 Purpose: Compare two Obstacles by position
 Input: obj1, obj2
 Output: True if obj1's position is less than or equal to obj2's position
 */
bool operator<=(const Obstacle& obj1, const Obstacle& obj2)
{
    return obj1.position <= obj2.position;
}

/*
 Function: operator>
 Purpose: Compare two Obstacles by position
 Input: obj1, obj2
 Output: True if obj1's position is greater than obj2's position
 */
bool operator>(const Obstacle& obj1, const Obstacle& obj2)
{
    return obj1.position > obj2.position;
}

/*
 Function: operator>=
 Purpose: Compare two Obstacles by position
 Input: obj1, obj2
 Output: True if obj1's position is greater than or equal to obj2's position
 */
bool operator>=(const Obstacle& obj1, const Obstacle& obj2)
{
    return obj1.position >= obj2.position;
}

/*
 Function: operator==
 Purpose: Check if two Obstacles are equal (same position and name)
 Input: obj1, obj2
 Output: True if Obstacles have same position and name
 */
bool operator==(const Obstacle& obj1, const Obstacle& obj2)
{
    if (obj1.position != obj2.position) return false;

    if (obj1.obstacle_name == nullptr && obj2.obstacle_name == nullptr) return true;

    if (obj1.obstacle_name == nullptr || obj2.obstacle_name == nullptr) return false;

    return strcmp(obj1.obstacle_name, obj2.obstacle_name) == 0;
}

/*
 Function: operator!=
 Purpose: Check if two Obstacles are not equal
 Input: obj1, obj2
 Output: True if Obstacles are not equal
 */
bool operator!=(const Obstacle& obj1, const Obstacle& obj2)
{
    return !(obj1 == obj2);
}
