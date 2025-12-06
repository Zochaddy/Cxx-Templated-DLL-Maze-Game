/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/30/2025
 zbasler@pdx.edu
 gamedriver.h
 Assignment #2
 Purpose: Header file for game driver - manages game operations.
*/

#ifndef GAMEDRIVER_H
#define GAMEDRIVER_H

#include "Obstacles.h"
#include "KidObstacle.h"
#include "TeenObstacle.h"
#include "AdultObstacle.h"
#include "DLL.h"

class GameDriver
{
public:
    GameDriver();
    ~GameDriver();

    void run();

protected:
    DLL<KidObstacle> kid_obstacles;
    DLL<TeenObstacle> teen_obstacles;
    DLL<AdultObstacle> adult_obstacles;

    void display_menu();
    void populate_random_obstacles();
    void play_game();
    void display_all_obstacles();

    void play_kid_level(int& position, int& candy, int& health, int& completed, bool& quit);
    void play_teen_level(int& position, int& candy, int& health, int& completed, bool& quit);
    void play_adult_level(int& position, int& candy, int& health, int& completed, bool& quit);
    void display_results(int position, int candy, int health, int completed, int total, bool quit);

    int get_total_obstacles() const;
};

#endif
