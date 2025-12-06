/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/30/2025
 zbasler@pdx.edu
 GameDriver.cpp
 Assignment #2
 Purpose: Implementation file for game driver - interactive gameplay with user choices.
*/

#include "gamedriver.h"
#include "Exceptions.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

/*
 Function: Constructor
 Purpose: Initialize the game driver and seed random number generator
 Input: None
 Output: GameDriver object with random seed initialized
 */
GameDriver::GameDriver()
{
    srand(time(0));
}

/*
 Function: Destructor
 Purpose:
 Input: None
 Output: None
 */
GameDriver::~GameDriver() {}

/*
 Function: run()
 Purpose: Main game loop - displays menu and handles user choices
 Input: None
 Output: None, runs until user chooses to exit
 */
void GameDriver::run()
{
    int choice = 0;

    cout << "\nWelcome to the Haunted Maze Game!" << endl;

    do
    {
        display_menu();
        cin >> choice;

        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number." << endl;
        }
        else
        {
            switch(choice)
            {
                case 1:
                    populate_random_obstacles();
                    break;
                case 2:
                    play_game();
                    break;
                case 3:
                    display_all_obstacles();
                    break;
                case 4:
                    cout << "\nThanks for playing! Happy Halloween!" << endl;
                    break;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        }

    } while(choice != 4);
}

/*
 Function: display_menu()
 Purpose: Display the main menu options to the user
 Input: None
 Output: Menu printed to console
 */
void GameDriver::display_menu()
{
    cout << "\nMAIN MENU" << endl;
    cout << "1. Populate Random Obstacles" << endl;
    cout << "2. Play Game" << endl;
    cout << "3. Display All Obstacles" << endl;
    cout << "4. Exit" << endl;
    cout << "Enter your choice: ";
}

/*
 Function: populate_random_obstacles()
 Purpose: Create random obstacles for all three difficulty levels
 Input: None
 Output: Obstacles inserted into respective DLLs; catches and handles exceptions
 */
void GameDriver::populate_random_obstacles()
{
    try
    {
        cout << "\nPopulating random obstacles..." << endl;

        const char* kid_names[] = {"Pumpkin Patch", "Candy Corn Hill", "Scarecrow Field", "Hayride Corner"};
        const char* kid_prizes[] = {"Golden Pumpkin", "Chocolate Bar", "Candy Basket", "Lollipop"};

        int num_kids = rand() % 3 + 3;
        for(int i = 0; i < num_kids; ++i)
        {
            int idx = rand() % 4;
            KidObstacle kid(kid_names[idx], "Solve the riddle!", rand() % 10 + 1, kid_prizes[idx], rand() % 15 + 5);
            kid_obstacles.insert_at_tail(kid);
        }
        cout << "Created " << num_kids << " kid obstacles" << endl;

        const char* teen_names[] = {"Haunted Hallway", "Spider's Lair", "Ghost Chamber", "Skeleton Den"};
        const string teen_sounds[] = {"Creaking door", "Howling wind", "Chains rattling", "Ghostly moan"};

        int num_teens = rand() % 3 + 3;
        for(int i = 0; i < num_teens; ++i)
        {
            int idx = rand() % 4;
            TeenObstacle teen(teen_names[idx], "Choose wisely!", rand() % 20 + 10, teen_sounds[idx], rand() % 5 + 1);
            teen_obstacles.insert_at_tail(teen);
        }
        cout << "Created " << num_teens << " teen obstacles" << endl;

        const char* adult_names[] = {"Death Trap", "Torture Chamber", "Pit of Despair", "Horror's End"};

        int num_adults = rand() % 3 + 3;
        for(int i = 0; i < num_adults; ++i)
        {
            int idx = rand() % 4;
            AdultObstacle adult(adult_names[idx], rand() % 30 + 15, "Survive if you can!", rand() % 25 + 10, (rand() % 50 + 40) / 100.0);
            adult_obstacles.insert_at_tail(adult);
        }
        cout << "Created " << num_adults << " adult obstacles" << endl;
        cout << "Total obstacles: " << (num_kids + num_teens + num_adults) << endl;
    }
    catch (const InvalidCandyException& e)
    {
        cout << "\nError creating kid obstacle!" << endl;
        cout << "Invalid candy value: " << e.attempted_candy << endl;
        cout << "Error: " << e.error_message << endl;
    }
    catch (const InvalidDamageException& e)
    {
        cout << "\nError creating adult obstacle!" << endl;
        cout << "Invalid damage value: " << e.attempted_damage << endl;
        cout << "Error: " << e.error_message << endl;
    }
    catch (const InvalidProbabilityException& e)
    {
        cout << "\nError creating adult obstacle!" << endl;
        cout << "Invalid probability value: " << e.attempted_probability << endl;
        cout << "Error: " << e.error_message << endl;
    }
    catch (const InvalidPenaltyException& e)
    {
        cout << "\nError creating teen obstacle!" << endl;
        cout << "Invalid penalty value: " << e.attempted_penalty << endl;
        cout << "Error: " << e.error_message << endl;
    }
    catch (const InvalidPositionException& e)
    {
        cout << "\nError creating obstacle!" << endl;
        cout << "Invalid position value: " << e.attempted_position << endl;
        cout << "Error: " << e.error_message << endl;
    }
    catch (const InvalidInputException& e)
    {
        cout << "\nError creating obstacle!" << endl;
        cout << "Field: " << e.field_name << endl;
        cout << "Error: " << e.error_message << endl;
    }
    catch (...)
    {
        cout << "Unknown error occurred while creating obstacles" << endl;
    }
}

/*
 Function: play_game()
 Purpose: Start the game - player navigates through all three difficulty levels
 Input: None
 Output: Game results displayed at end
 */
void GameDriver::play_game()
{
    int total = get_total_obstacles();

    if(total == 0)
    {
        cout << "\nNo obstacles! Please populate obstacles first (Option 1)." << endl;
        return;
    }

    cout << "\nStarting Haunted Maze Game" << endl;
    cout << "Total obstacles: " << total << endl;

    int position = 0;
    int candy = 0;
    int health = 100;
    int completed = 0;
    bool quit = false;

    cout << "Starting Health: " << health << endl;
    cout << "Starting Position: " << position << endl;

    play_kid_level(position, candy, health, completed, quit);

    if(health > 0 && !quit)
    {
        play_teen_level(position, candy, health, completed, quit);
    }

    if(health > 0 && !quit)
    {
        play_adult_level(position, candy, health, completed, quit);
    }

    display_results(position, candy, health, completed, total, quit);
}

/*
 Function: play_kid_level()
 Purpose: Navigate through kid-level obstacles with riddles
 Input: position, candy, health, completed, quit
 Output: Updates game state variables based on player choices
 */
void GameDriver::play_kid_level(int& position, int& candy, int& health, int& completed, bool& quit)
{
    int count = kid_obstacles.count();
    if (count == 0) return;

    cout << "\nPHASE 1: Kid Maze" << endl;
    cout << "Obstacles: " << count << endl;

    cin.ignore(1000, '\n');

    for (int i = 0; i < count && health > 0 && !quit; ++i)
    {
        KidObstacle temp;
        kid_obstacles.retrieve(temp, i);

        cout << "\nKid Obstacle #" << (i+1) << " of " << count << endl;
        cout << temp << endl;
        cout << "\nCurrent Stats:" << endl;
        cout << "Position: " << position << " | Health: " << health << " | Candy: " << candy << endl;

        const list<string>& obstacle_riddles = temp.get_riddles();

        if (obstacle_riddles.empty())
        {
            cout << "\nNo riddles available for this obstacle!" << endl;
            position += 2;
            completed++;
            continue;
        }

        int riddle_idx = rand() % obstacle_riddles.size();
        auto it = obstacle_riddles.begin();
        advance(it, riddle_idx);

        const string answers[] = {"clock", "egg", "candle", "towel", "cold"};

        cout << "\nRIDDLE TIME!" << endl;
        cout << *it << endl;
        cout << "\nYour answer: ";

        string answer;
        getline(cin, answer);
        for (char& c : answer) c = tolower(c);

        if (riddle_idx < 5 && answer == answers[riddle_idx])
        {
            int earned = rand() % 10 + 5;
            candy += earned;
            cout << "\nCORRECT! Earned " << earned << " candy pieces!" << endl;

            if (rand() % 3 == 0)
            {
                int bonus = rand() % 4 + 2;
                cout << "BONUS: Jump forward " << bonus << " extra spaces!" << endl;
                position += bonus;
            }

            position += 3;
        }
        else
        {
            cout << "\nWRONG! The answer was: " << answers[riddle_idx] << endl;
            position -= 2;
            if (position < 0) position = 0;
            candy += 2;
            cout << "Moved back 2 spaces, but found 2 candy pieces!" << endl;
        }

        completed++;

        if (i < count - 1)
        {
            cout << "\nPress ENTER to continue, or type 'back' or 'quit': ";
            string nav;
            getline(cin, nav);
            if (nav == "back" && i > 0)
            {
                cout << "Going back...\n"; i -= 2;
            }
            else if (nav == "quit")
            {
                quit = true;
                cout << "Exiting maze...\n";
            }
        }
    }

    if (!quit && health > 0)
        cout << "\nPhase 1 Complete! Candy: " << candy << endl;
}

/*
 Function: play_teen_level()
 Purpose: Navigate through teen-level obstacles with route choices
 Input: position, candy, health, completed, quit
 Output: Updates game state variables based on player choices
 */
void GameDriver::play_teen_level(int& position, int& candy, int& health, int& completed, bool& quit)
{
    int count = teen_obstacles.count();
    if (count == 0) return;

    cout << "\nPHASE 2: Teen Maze" << endl;
    cout << "Obstacles: " << count << endl;

    for (int i = 0; i < count && health > 0 && !quit; ++i)
    {
        TeenObstacle temp;
        teen_obstacles.retrieve(temp, i);

        cout << "\n" << temp << endl;
        cout << "Position: " << position << " | Health: " << health << " | Candy: " << candy << endl;

        const string routes[] = {
            "Dark hallway with cobwebs",
            "Narrow passage with dripping water",
            "Creaky staircase going down",
            "Misty corridor with shadows",
            "Boarded up doorway"
        };

        int correct_route = rand() % 3 + 1;

        cout << "\n Three escape routes appear before you:" << endl;
        int r1 = rand() % 5, r2 = rand() % 5, r3 = rand() % 5;
        cout << "1. " << routes[r1] << endl;
        cout << "2. " << routes[r2] << endl;
        cout << "3. " << routes[r3] << endl;
        cout << "\nChoose your escape route (1-3): ";

        int choice;
        cin >> choice;
        cin.ignore(1000, '\n');

        if (cin.fail() || choice < 1 || choice > 3)
        {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "\nInvalid choice! You panic and stumble!" << endl;
            health -= 10;
            position -= 5;
            cout << "Lost 10 health from panic" << endl;
            cout << "Moved back 5 steps" << endl;
        }
        else if (choice == correct_route)
        {
            cout << "\nPerfect choice! You found the safe route!" << endl;
            position += 5;
            cout << "Moved forward 5 spaces (position: " << position << ")" << endl;
        }
        else
        {
            int penalty = rand() % 5 + 1;
            cout << "\nWrong route! You triggered a trap!" << endl;
            cout << "Moved back " << penalty << " steps" << endl;
            position -= penalty;
            if (position < 0) position = 0;

            health -= 8;
            cout << "Lost 8 health from the trap (health: " << health << ")" << endl;
        }

        completed++;

        if (i < count - 1 && health > 0)
        {
            cout << "\nPress ENTER to continue, or type 'back' or 'quit': ";
            string nav;
            getline(cin, nav);
            if (nav == "back" && i > 0)
            {
                cout << "Retracing steps...\n"; health += 3; i -= 2;
            }
            else if (nav == "quit")
            {
                quit = true;
                cout << "Fleeing maze...\n";
            }
        }
    }

    if (!quit && health > 0)
        cout << "\nPhase 2 Complete!" << endl;
}

/*
 Function: play_adult_level()
 Purpose: Navigate through adult-level obstacles with deadly traps
 Input: position, candy, health, completed, quit
 Output: Updates game state variables based on survival rolls
 */
void GameDriver::play_adult_level(int& position, int& candy, int& health, int& completed, bool& quit)
{
    int count = adult_obstacles.count();
    if (count == 0) return;

    cout << "\nPHASE 3: Adult Maze" << endl;
    cout << "Obstacles: " << count << endl;
    cout << "WARNING: Deadly traps ahead!\n" << endl;

    for (int i = 0; i < count && health > 0 && !quit; ++i)
    {
        AdultObstacle temp;
        adult_obstacles.retrieve(temp, i);

        cout << "\n" << temp << endl;
        cout << "Position: " << position << " | Health: " << health << " | Candy: " << candy << endl;

        const string trap_types[] = {
            "Swinging blade trap",
            "Spike pit",
            "Poison dart wall",
            "Collapsing floor",
            "Fire trap"
        };

        int trap_type = rand() % 5;
        cout << "\n TRAP DETECTED: " << trap_types[trap_type] << endl;

        cout << "\nHow do you proceed?" << endl;
        cout << "1. Rush through quickly" << endl;
        cout << "2. Move carefully and slowly" << endl;
        cout << "3. Look for a bypass mechanism" << endl;
        cout << "4. Use candy to bribe your way past (costs 10 candy, reduces damage 50%)" << endl;
        cout << "\nYour choice (1-4): ";

        int choice;
        cin >> choice;
        cin.ignore(1000, '\n');

        double roll = (rand() % 100) / 100.0;
        int base_damage = 15 + rand() % 10;
        double survival_bonus = 0.0;

        if (cin.fail() || choice < 1 || choice > 4)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nHesitation is deadly! The trap activates!" << endl;
            health -= base_damage * 2;
            cout << "Massive damage: " << (base_damage * 2) << " HP" << endl;
        }
        else if (choice == 4 && candy >= 10)
        {
            candy -= 10;
            base_damage /= 2;
            survival_bonus = 0.2;
            cout << "\n Used 10 candy! Damage reduced and survival chance increased!" << endl;
        }
        else if (choice == 4 && candy < 10)
        {
            cout << "\n Not enough candy! You stumble!" << endl;
            base_damage += 5;
        }
        else
        {
            // Random chance based on choice
            if (choice == 1) survival_bonus = 0.1;
            if (choice == 2) survival_bonus = 0.15;
            if (choice == 3) survival_bonus = 0.25;
        }

        cout << "\nRolling for survival..." << endl;
        cout << "You rolled: " << (int)(roll * 100) << "%" << endl;

        if (roll < (0.5 + survival_bonus))
        {
            cout << "\n SURVIVED! You made it through!" << endl;
            cout << "Damage taken: " << base_damage << " HP" << endl;
            health -= base_damage;
        }
        else
        {
            cout << "\n CRITICAL HIT! The trap caught you!" << endl;
            int critical_damage = base_damage * 2;
            cout << "Damage taken: " << critical_damage << " HP" << endl;
            health -= critical_damage;
        }

        cout << "Current health: " << health << " HP" << endl;

        if (health > 0)
        {
            position += 7;
            completed++;
            cout << "Moved forward 7 spaces (position: " << position << ")" << endl;
        }
        else
        {
            cout << "\nYou have fallen..." << endl;
            break;
        }

        if (i < count - 1 && health > 0)
        {
            cout << "\nPress ENTER for next challenge, or type 'back' or 'quit': ";
            string nav;
            getline(cin, nav);
            if (nav == "back" && i > 0)
            {
                cout << "Retreating...\n"; health += 5; i -= 2;
            }
            else if (nav == "quit")
            {
                quit = true;
                cout << "Escaping maze...\n";
            }
        }
    }

    if (!quit && health > 0)
        cout << "\nPHASE 3 COMPLETE! YOU SURVIVED THE ADULT MAZE!" << endl;
}

/*
 Function: display_results()
 Purpose: Display final game statistics and determine outcome
 Input: position, candy, health, completed, total, quit
 Output: Final stats and victory/defeat message printed to console
 */
void GameDriver::display_results(int position, int candy, int health, int completed, int total, bool quit)
{
    cout << "\nGAME OVER" << endl;

    if(quit)
    {
        cout << "You left the maze early" << endl;
    }
    else if(health <= 0)
    {
        cout << "You didn't make it through" << endl;
    }
    else
    {
        cout << "You survived the maze!" << endl;
    }

    cout << "\nFinal Stats:" << endl;
    cout << "Obstacles Completed: " << completed << "/" << total << endl;
    cout << "Final Position: " << position << endl;
    cout << "Candy Collected: " << candy << endl;
    cout << "Final Health: " << health << endl;

    if(health > 80 && completed == total)
    {
        cout << "Perfect run! Maze master!" << endl;
    }
    else if(health > 50 && completed >= total * 3 / 4)
    {
        cout << "Great job!" << endl;
    }
    else if(health > 0)
    {
        cout << "You survived!" << endl;
    }
}

/*
 Function: display_all_obstacles()
 Purpose: Display all obstacles currently in the game
 Input: None
 Output: All obstacles from all three levels printed to console
 */
void GameDriver::display_all_obstacles()
{
    cout << "\nAll Obstacles" << endl;

    int total = get_total_obstacles();

    if(total == 0)
    {
        cout << "No obstacles in maze yet!" << endl;
        return;
    }

    cout << "\nKid Obstacles: " << kid_obstacles.count() << endl;
    kid_obstacles.display();

    cout << "\nTeen Obstacles: " << teen_obstacles.count() << endl;
    teen_obstacles.display();

    cout << "\nAdult Obstacles: " << endl;
    adult_obstacles.display();

    cout << "\nTotal: " << total << endl;
}

/*
 Function: get_total_obstacles() const
 Purpose: Calculate total number of obstacles across all levels
 Input: None
 Output: Returns total count of all obstacles
 */
int GameDriver::get_total_obstacles() const
{
    return kid_obstacles.count() + teen_obstacles.count() + adult_obstacles.count();
}
