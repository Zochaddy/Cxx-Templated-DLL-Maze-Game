/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 AdultObstacle.cpp
 Assignment #2
 Purpose: Implementation file for the AdultObstacle class.
*/

#include "AdultObstacle.h"
#include "Exceptions.h"
#include <iostream>

using namespace std;

/*
 Function: Default Constructor
 Purpose: Initialize an AdultObstacle with default values
 Input: None
 Output: An AdultObstacle object with default values
 */
AdultObstacle::AdultObstacle(): Obstacle(), trap_damage(0), survival_chance(0.0) {}

/*
 Function: Parameterized Constructor
 Purpose: Initialize an AdultObstacle with provided values
 Input: name, position, message,trap_damage, survival_chance
 Output: An AdultObstacle object with the provided data
 */
AdultObstacle::AdultObstacle(const char* name, int position, const string& message, int trap_damage, double survival_chance): Obstacle(name, message, position),trap_damage(trap_damage),survival_chance(survival_chance) {}

/*
 Function: operator<<
 Purpose: Display an AdultObstacle's data to output stream
 Input: out
 Output: output stream, displays AdultObstacle
 */
ostream& operator<<(ostream& out, const AdultObstacle& obstacle)
{
    out << "Adult Obstacle" << endl;
    out << static_cast<const Obstacle&>(obstacle) << endl;
    out << "Trap Damage: " << obstacle.trap_damage << endl;
    out << "Survival Chance: " << (obstacle.survival_chance * 100) << "%" << endl;
    return out;
}

/*
 Function: operator>>
 Purpose: Read AdultObstacle data from input stream with validation
 Input: in, obstacle
 Output: None, or Exception
 */
istream& operator>>(istream& in, AdultObstacle& obstacle)
{
    in >> static_cast<Obstacle&>(obstacle);

    cout << "Enter trap damage: ";
    in >> obstacle.trap_damage;

    if (in.fail())
    {
        in.clear();
        throw InvalidInputException("trap_damage", "Invalid input type for trap damage");
    }

    if (obstacle.trap_damage < 0)
    {
        throw InvalidDamageException(obstacle.trap_damage, "Trap damage must be non-negative");
    }

    cout << "Enter survival chance (0.0 - 1.0): ";
    in >> obstacle.survival_chance;

    if (in.fail())
    {
        in.clear();
        throw InvalidInputException("survival_chance", "Invalid input type for survival chance");
    }

    if (obstacle.survival_chance < 0.0 || obstacle.survival_chance > 1.0)
    {
        throw InvalidProbabilityException(obstacle.survival_chance, "Survival chance must be between 0.0 and 1.0");
    }

    return in;
}

/*
 Function: operator-
 Purpose: Subtract one AdultObstacle's trap_damage from another
 Input: obj1, obj2
 Output: New AdultObstacle with subtracted trap_damage
 */
AdultObstacle operator-(const AdultObstacle& obj1, const AdultObstacle& obj2)
{
    AdultObstacle result = obj1;
    result.trap_damage = obj1.trap_damage - obj2.trap_damage;

    if (result.trap_damage < 0)
    {
        result.trap_damage = 0;
    }

    return result;
}

/*
 Function: operator++()
 Purpose: Increment trap_damage by 10
 Input: None
 Output: incremented trap_damage
 */
AdultObstacle& AdultObstacle::operator++()
{
    trap_damage += 10;
    return *this;
}

/*
 Function: operator++(int)
 Purpose: Increment trap_damage by 10, return old value
 Input: int
 Output: New trap damage
 */
AdultObstacle AdultObstacle::operator++(int)
{
    AdultObstacle temp = *this;
    trap_damage += 10;
    return temp;
}

/*
 Function: operator-=
 Purpose: Subtract another AdultObstacle's trap_damage from this one
 Input: other
 Output: AdultObstacle with updated trap_damage
 */
AdultObstacle& AdultObstacle::operator-=(const AdultObstacle& other)
{
    trap_damage -= other.trap_damage;

    if(trap_damage < 0)
    {
        trap_damage = 0;
    }

    return *this;
}

/*
 Function: operator
 Purpose: Compare two AdultObstacles by trap_damage
 Input: obj1, obj2
 Output: True if obj1's trap_damage is less than obj2's
 */
bool operator<(const AdultObstacle& obj1, const AdultObstacle& obj2)
{
     return obj1.trap_damage < obj2.trap_damage;
}

/*
 Function: operator<=
 Purpose: Compare two AdultObstacles by trap_damage
 Input: obj1, obj2
 Output: True if obj1's trap_damage is less than or equal to obj2's
 */
bool operator<=(const AdultObstacle& obj1, const AdultObstacle& obj2)
{
     return obj1.trap_damage <= obj2.trap_damage;
}

/*
 Function: operator>
 Purpose: Compare two AdultObstacles by trap_damage
 Input: obj1, obj2
 Output: True if obj1's trap_damage is greater than obj2's
 */
bool operator>(const AdultObstacle& obj1, const AdultObstacle& obj2)
{
     return obj1.trap_damage > obj2.trap_damage;
}

/*
 Function: operator>=
 Purpose: Compare two AdultObstacles by trap_damage
 Input: obj1, obj2
 Output: True if obj1's trap_damage is greater than or equal to obj2's
 */
bool operator>=(const AdultObstacle& obj1, const AdultObstacle& obj2)
{
     return obj1.trap_damage >= obj2.trap_damage;
}

/*
 Function: operator==
 Purpose: Check if two AdultObstacles are equal
 Input: obj1, obj2
 Output: True if AdultObstacles have same trap_damage and position
 */
bool operator==(const AdultObstacle& obj1, const AdultObstacle& obj2)
{
    return (obj1.trap_damage == obj2.trap_damage && obj1.position == obj2.position);
}

/*
 Function: operator!=
 Purpose: Check if two AdultObstacles are not equal
 Input: obj1, obj2
 Output: True if AdultObstacles are not equal
 */
bool operator!=(const AdultObstacle& obj1, const AdultObstacle& obj2)
{
     return !(obj1 == obj2);
}
