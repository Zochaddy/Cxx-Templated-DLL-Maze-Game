/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/30/2025
 zbasler@pdx.edu
 Exceptions.h
 Assignment #2
 Purpose: Exception structs for operator overloading error handling.
*/

#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <string>

using namespace std;

struct InvalidInputException
{
    string field_name;
    string error_message;

    InvalidInputException(const string& field, const string& msg) : field_name(field), error_message(msg) {}
};

struct InvalidPositionException
{
    int attempted_position;
    string error_message;

    InvalidPositionException(int pos, const string& msg) : attempted_position(pos), error_message(msg) {}
};

struct InvalidDamageException
{
    int attempted_damage;
    string error_message;

    InvalidDamageException(int damage, const string& msg) : attempted_damage(damage), error_message(msg) {}
};

struct InvalidCandyException
{
    int attempted_candy;
    string error_message;

    InvalidCandyException(int candy, const string& msg) : attempted_candy(candy), error_message(msg) {}
};

struct InvalidProbabilityException
{
    double attempted_probability;
    string error_message;

    InvalidProbabilityException(double prob, const string& msg) : attempted_probability(prob), error_message(msg) {}
};

struct InvalidPenaltyException
{
    int attempted_penalty;
    string error_message;

    InvalidPenaltyException(int penalty, const string& msg) : attempted_penalty(penalty), error_message(msg) {}
};

#endif
