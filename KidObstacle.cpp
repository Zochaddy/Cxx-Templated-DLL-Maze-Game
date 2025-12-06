/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/22/2025
 zbasler@pdx.edu
 KidObstacle.cpp
 Assignment #2
 Purpose: Implementation file for the KidObstacle class.
*/

#include "KidObstacle.h"
#include "Exceptions.h"
#include <iostream>
#include <cstring>

using namespace std;

/*
 Function: Default Constructor
 Purpose: Initialize a KidObstacle with default values
 Input: None
 Output: A KidObstacle object with default values
 */
KidObstacle::KidObstacle() : Obstacle(), prize_name(nullptr), candy_collected(0), riddles()
{
    riddles.push_back("What has a face and two hands but no arms or legs?");
    riddles.push_back("What has to be broken before you can use it?");
    riddles.push_back("I'm tall when I'm young and short when I'm old. What am I?");
    riddles.push_back("What gets wet while drying?");
    riddles.push_back("What can you catch but not throw?");
}

/*
 Function: Parameterized Constructor
 Purpose: Initialize a KidObstacle with provided values and populate riddles list
 Input: name, message, position, prize, candy_count
 Output: A KidObstacle object with the provided data
 */
KidObstacle::KidObstacle(const char* name, const string& message, int position, const char* prize, int candy_count): Obstacle(name, message, position),prize_name(nullptr),candy_collected(candy_count),riddles()
{
    if(prize)
    {
        prize_name = new char[strlen(prize)+1];
        strcpy(prize_name, prize);
    }

    // Populate the riddles list
    riddles.push_back("What has a face and two hands but no arms or legs?");
    riddles.push_back("What has to be broken before you can use it?");
    riddles.push_back("I'm tall when I'm young and short when I'm old. What am I?");
    riddles.push_back("What gets wet while drying?");
    riddles.push_back("What can you catch but not throw?");
}

/*
 Function: Copy Constructor
 Purpose: Create a deep copy of another KidObstacle
 Input: source - the KidObstacle to copy from
 Output: A new KidObstacle with copied data
 */
KidObstacle::KidObstacle(const KidObstacle& source): Obstacle(source), prize_name(nullptr), candy_collected(source.candy_collected),riddles(source.riddles)
{
    if(source.prize_name)
    {
        prize_name = new char[strlen(source.prize_name)+1];
        strcpy(prize_name,source.prize_name);
    }
}

/*
 Function: Destructor
 Purpose: Deallocate dynamic memory for prize_name
 Input: None
 Output: Memory freed for prize_name
 */
KidObstacle::~KidObstacle()
{
    if(prize_name)
    {
        delete[] prize_name;
        prize_name = nullptr;
    }
}

/*
 Function: operator=
 Purpose: Perform deep copy assignment from another KidObstacle
 Input: source
 Output: Reference to this KidObstacle
 */
KidObstacle& KidObstacle::operator=(const KidObstacle& source)
{
    if(this == &source)
    {
        return *this;
    }

    Obstacle::operator=(source);

    if(prize_name)
    {
        delete[] prize_name;
        prize_name = nullptr;
    }

    if(source.prize_name)
    {
        prize_name = new char[strlen(source.prize_name)+1];
        strcpy(prize_name, source.prize_name);
    }

    candy_collected = source.candy_collected;
    riddles = source.riddles;

    return *this;
}

/*
 Function: operator+=
 Purpose: Add another KidObstacle's candy and position to this one
 Input: other
 Output: Reference to this KidObstacle with updated values
 */
KidObstacle& KidObstacle::operator+=(const KidObstacle& other)
{
    candy_collected += other.candy_collected;
    position += other.position;
    return *this;
}

/*
 Function: operator++
 Purpose: Increment candy_collected by 1
 Input: None
 Output: Reference to this KidObstacle with incremented candy
 */
KidObstacle& KidObstacle::operator++()
{
    ++candy_collected;
    return *this;
}

/*
 Function: operator++(int)
 Purpose: Increment candy_collected by 1, return old value
 Input: int
 Output: KidObstacle before increment
 */
KidObstacle KidObstacle::operator++(int)
{
    KidObstacle temp = *this;
    candy_collected++;
    return temp;
}

/*
 Function: operator+
 Purpose: Add two KidObstacles' candy and positions together
 Input: obj1, obj2
 Output: New KidObstacle with combined values
 */
KidObstacle operator+(const KidObstacle& obj1, const KidObstacle& obj2)
{
    KidObstacle result = obj1;
    result.candy_collected = obj1.candy_collected + obj2.candy_collected;
    result.position = obj1.position + obj2.position;
    return result;
}

/*
 Function: operator<<
 Purpose: Display a KidObstacle's data to output stream
 Input: out, obstacle
 Output: KidObstacle data written
 */
ostream& operator<<(ostream& out, const KidObstacle& obstacle)
{
    out << "\nKid Obstacle" << endl;
    out << static_cast<const Obstacle&>(obstacle) << endl;
    if(obstacle.prize_name)
    {
        out << "Prize: " << obstacle.prize_name << endl;
    }
    else
    {
        out << "No Prize" << endl;
    }
    out << "Candy Collected: " << obstacle.candy_collected << endl;
    out << "Riddles Available: " << obstacle.riddles.size();
    return out;
}

/*
 Function: operator>>
 Purpose: Read KidObstacle data from input stream with validation
 Input: in, obstacle
 Output: None or throws exceptions on invalid input
 */
istream& operator>>(istream& in, KidObstacle& obstacle)
{
    in >> static_cast<Obstacle&>(obstacle);

    cout << "Enter prize name: ";
    string temp_prize;
    getline(in, temp_prize);

    if(temp_prize.empty())
    {
        throw InvalidInputException("prize_name", "Prize name cannot be empty");
    }

    // Delete old prize and allocate new memory
    if (obstacle.prize_name)
    {
        delete[] obstacle.prize_name;
    }

    obstacle.prize_name = new char[temp_prize.length() + 1];
    strcpy(obstacle.prize_name, temp_prize.c_str());

    cout << "Enter candy collected: ";
    in >> obstacle.candy_collected;

    if (in.fail())
    {
        in.clear();
        throw InvalidInputException("candy_collected", "Invalid input type for candy count");
    }

    if (obstacle.candy_collected < 0)
    {
        throw InvalidCandyException(obstacle.candy_collected, "Candy count must be non-negative");
    }

    return in;
}

/*
 Function: get_riddles
 Purpose: Get the list of riddles for this obstacle
 Input: None
 Output: Reference to the riddles list
 */
const list<string>& KidObstacle::get_riddles() const
{
    return riddles;
}

/*
 Function: operator<
 Purpose: Compare two KidObstacles by candy_collected
 Input: obj1, obj2
 Output: True if obj1's candy_collected is less than obj2's
 */
bool operator<(const KidObstacle& obj1, const KidObstacle& obj2)
{
    return obj1.candy_collected < obj2.candy_collected;
}

/*
 Function: operator<=
 Purpose: Compare two KidObstacles by candy_collected
 Input: obj1, obj2
 Output: True if obj1's candy_collected is less than or equal to obj2's
 */
bool operator<=(const KidObstacle& obj1, const KidObstacle& obj2)
{
    return obj1.candy_collected <= obj2.candy_collected;
}

/*
 Function: operator>
 Purpose: Compare two KidObstacles by candy_collected
 Input: obj1, obj2
 Output: True if obj1's candy_collected is greater than obj2's
 */
bool operator>(const KidObstacle& obj1, const KidObstacle& obj2)
{
    return obj1.candy_collected > obj2.candy_collected;
}

/*
 Function: operator>=
 Purpose: Compare two KidObstacles by candy_collected
 Input: obj1, obj2
 Output: True if obj1's candy_collected is greater than or equal to obj2's
 */
bool operator>=(const KidObstacle& obj1, const KidObstacle& obj2)
{
    return obj1.candy_collected >= obj2.candy_collected;
}

/*
 Function: operator==
 Purpose: Check if two KidObstacles are equal
 Input: obj1, obj2
 Output: True if KidObstacles have same candy, position, and prize name
 */
bool operator==(const KidObstacle& obj1, const KidObstacle& obj2)
{
    if (obj1.candy_collected != obj2.candy_collected) return false;

    if (obj1.position != obj2.position) return false;

    if (obj1.prize_name == nullptr && obj2.prize_name == nullptr) return true;

    if (obj1.prize_name == nullptr || obj2.prize_name == nullptr) return false;

    return strcmp(obj1.prize_name, obj2.prize_name) == 0;
}

/*
 Function: operator!=
 Purpose: Check if two KidObstacles are not equal
 Input: obj1, obj2
 Output: True if KidObstacles are not equal
 */
bool operator!=(const KidObstacle& obj1, const KidObstacle& obj2)
{
    return !(obj1 == obj2);
}
