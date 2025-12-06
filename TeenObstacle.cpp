/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 TeenObstacle.cpp
 Assignment #2
 Purpose: Implementation file for the TeenObstacle class.
*/

#include "TeenObstacle.h"
#include "Exceptions.h"
#include <iostream>

using namespace std;

/*
 Function: Default Constructor
 Purpose: Initialize a TeenObstacle with default values
 Input: None
 Output: A TeenObstacle object with default values
 */
TeenObstacle::TeenObstacle(): Obstacle(), scary_sound(""), penalty_steps(0) {}

/*
 Function: Parameterized Constructor
 Purpose: Initialize a TeenObstacle with provided values
 Input: name, message, position,sound, penalty_steps
 Output: A TeenObstacle object with the provided data
 */
TeenObstacle::TeenObstacle(const char* name, const string& message, int position, const string& sound, int penalty_steps): Obstacle(name, message, position),scary_sound(sound),penalty_steps(penalty_steps) {}

/*
 Function: operator+=
 Purpose: Add another TeenObstacle's penalty_steps and position to this one
 Input: other
 Output: TeenObstacle with updated values
 */
TeenObstacle& TeenObstacle::operator+=(const TeenObstacle& other)
{
    penalty_steps += other.penalty_steps;
    position += other.position;
    return *this;
}

/*
 Function: operator--
 Purpose: Decrement penalty_steps by 1
 Input: None
 Output: TeenObstacle with decremented penalty_steps
 */
TeenObstacle& TeenObstacle::operator--()
{
    if (penalty_steps > 0) 
    {
        --penalty_steps;
    }

    return *this;
}

/*
 Function: operator--(int)
 Purpose: Decrement penalty_steps by 1, return old value
 Input: int
 Output:TeenObstacle before decrement
 */
TeenObstacle TeenObstacle::operator--(int)
{
    TeenObstacle temp = *this;

    if (penalty_steps > 0)
    {
        penalty_steps--;
    }

    return temp;
}

/*
 Function: operator+
 Purpose: Add two TeenObstacles' penalty_steps and positions together
 Input: obj1, obj2
 Output: New TeenObstacle with combined values
 */
TeenObstacle operator+(const TeenObstacle& obj1, const TeenObstacle& obj2)
{
    TeenObstacle result = obj1;

    result.penalty_steps = obj1.penalty_steps + obj2.penalty_steps;
    result.position = obj1.position + obj2.position;

    return result;
}

/*
 Function: operator<<
 Purpose: Display a TeenObstacle's data to output stream
 Input: out, obstacle
 Output: TeenObstacle data written
 */
ostream& operator<<(ostream& out, const TeenObstacle& obstacle)
{
    out << "Teen Obstacle" << endl;
    out << static_cast<const Obstacle&>(obstacle) << endl;
    out << "Scary Sound: " << obstacle.scary_sound << endl;
    out << "Penalty Steps: " << obstacle.penalty_steps << endl;

    out << endl;
    return out;
}

/*
 Function: operator>>
 Purpose: Read TeenObstacle data from input stream with validation
 Input: in, obstacle
 Output: None, throws exceptions on invalid input
 */
istream& operator>>(istream& in, TeenObstacle& obstacle)
{
    in >> static_cast<Obstacle&>(obstacle);

    cout << "Enter scary sound: ";
    getline(in, obstacle.scary_sound);

    if(obstacle.scary_sound.empty())
    {
        throw InvalidInputException("scary_sound", "Scary sound cannot be empty");
    }

    cout << "Enter penalty steps: ";
    in >> obstacle.penalty_steps;

    if (in.fail())
    {
        in.clear();
        throw InvalidInputException("penalty_steps", "Invalid input type for penalty steps");
    }

    if (obstacle.penalty_steps < 0)
    {
        throw InvalidPenaltyException(obstacle.penalty_steps, "Penalty steps must be non-negative");
    }

    return in;
}

/*
 Function: operator<
 Purpose: Compare two TeenObstacles by penalty_steps
 Input: obj1, obj2
 Output: True if obj1's penalty_steps is less than obj2's
 */
bool operator<(const TeenObstacle& obj1, const TeenObstacle& obj2)
{
    return obj1.penalty_steps < obj2.penalty_steps;
}

/*
 Function: operator<=
 Purpose: Compare two TeenObstacles by penalty_steps
 Input: obj1, obj2
 Output: True if obj1's penalty_steps is less than or equal to obj2's
 */
bool operator<=(const TeenObstacle& obj1, const TeenObstacle& obj2)
{
    return obj1.penalty_steps <= obj2.penalty_steps;
}

/*
 Function: operator>
 Purpose: Compare two TeenObstacles by penalty_steps
 Input: obj1, obj2
 Output: True if obj1's penalty_steps is greater than obj2's
 */
bool operator>(const TeenObstacle& obj1, const TeenObstacle& obj2)
{
    return obj1.penalty_steps > obj2.penalty_steps;
}

/*
 Function: operator>=
 Purpose: Compare two TeenObstacles by penalty_steps
 Input: obj1, obj2
 Output: True if obj1's penalty_steps is greater than or equal to obj2's
 */
bool operator>=(const TeenObstacle& obj1, const TeenObstacle& obj2)
{
    return obj1.penalty_steps >= obj2.penalty_steps;
}

/*
 Function: operator==
 Purpose: Check if two TeenObstacles are equal
 Input: obj1, obj2
 Output: True if TeenObstacles have same penalty_steps and position
 */
bool operator==(const TeenObstacle& obj1, const TeenObstacle& obj2)
{
    return (obj1.penalty_steps == obj2.penalty_steps && obj1.position == obj2.position);
}

/*
 Function: operator!=
 Purpose: Check if two TeenObstacles are not equal
 Input: obj1, obj2
 Output: True if TeenObstacles are not equal
 */
bool operator!=(const TeenObstacle& obj1, const TeenObstacle& obj2)
{
    return !(obj1 == obj2);
}
