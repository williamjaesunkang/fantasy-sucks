/*
    My fantasy football team is so bad that I want to make projects that are related to it to cope about how bad my team is.
    This is purely for fun as a challenge for myself to learn C++.
*/
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

struct Player {
    string name;
    string position;
    string team;
    float points;
};

int main () {

    ifstream file("file directory/blah blah blah/FFBall.txt"); // Hiding the file address on my computer just trust me it all works fine
    if (!file) {
        cerr << "File does not exist!" << endl;
        return 1;
    } else {
        cout << "File successfully loaded." << endl;
    }

    Player p; // Declare 'p' as the individual players within the dataset

    // even knowing python doesn't help with learning how these things work
    vector<Player> roster;
    vector<Player> starters;
    vector<Player> tempBench;
    vector<Player> bench;
/*
    if I were to use a while() loop
    
    int i = 0 ;
    Player p;
    while ( file >> p.position >> p.points) {
    getline(file >> ws, p.name);
    cout << i << " " << p.name << " (" << p.position << ") " << p.points << endl;
    }=

*/
    for ( int i = 1 ; file >> p.position >> p.points >> p.team; i++) {   // reads "WR" and 16.2; stops when the file runs out
        getline(file >> ws, p.name);           // reads "Ja'Marr Chase"
        // cout << i << " " << p.name << " (" << p.position << ") " << p.points << endl;
        roster.push_back(p);
    }
    
    cout << "Loaded " << roster.size() << " Players" << endl;

    // sorts all players by the number of points they are projected for in a given week
    sort(roster.begin(), roster.end(), [](Player a, Player b ) {
    return a.points > b.points;
    });

    // iterates through the 'roster' vector to produce the same list as the previous for loop
    // i'd rather show the user a clean sorted list rather than the garbage i pulled from sleeper
    for ( Player pl : roster ) {
        cout << pl.name << " " << pl.team << " (" << pl.position << ") " << pl.points << endl;
    }

    /* 
        Now that the vector list has been sorted we need to set the starting lineup.
        QB: 1
        RB: 2
        WR: 2
        TE: 1
        FLEX (WR/RB/TE): 3
        DEF: 1

    */

    // each element in the map can be used to check limits for each data point that i want to include in the final vectors
    map<string, int> lineup;
    lineup["QB"]   = 1; // in this case 1 is the limit
    lineup["RB"]   = 2;
    lineup["WR"]   = 2; // and in this case it would be 2
    lineup["TE"]   = 1;
    lineup["FLEX"] = 3;
    lineup["DEF"]  = 1;

// the first order of business, as ive sorted the list in descending order, is to just pick the positions, see if they filled the positional
// requirement and then move onto the next position
// one of my big concerns is that since the list is already sorted... if i were to change the order around maybe it wouldnt produce the same team?
    for (Player pl : roster) {
        if ( lineup[pl.position] > 0 ) {
            starters.push_back(pl);
            lineup[pl.position]--;
        } else {
            tempBench.push_back(pl);
        }
    }
  
    // this temp set is used to sort which players are going to be on my FLEX and which ones are going to be banished to the bench
    // so actually instead of using two vectors like 'starters' and 'bench,' the temp set makes it easier in my head to sort everything
    // either that or this is how you're supposed to do it anyway
    for (Player pl : tempBench) { 
        if ( (pl.position == "RB" || pl.position == "WR" || pl.position == "TE") && lineup["FLEX"] > 0 ) {
            starters.push_back(pl);
            lineup["FLEX"]--;
        } else {
            bench.push_back(pl);
        }
    }

    // so much aura showing my bum starting lineup
    // realizing now that i didn't include their teams
    // will do that later im too tired
    // update: i did it
    cout << endl << "Now Showing Starting Lineup." << endl;

    for ( Player pl : starters ) {
        cout << pl.name << " " << pl.team << " (" << pl.position << ") " << pl.points << endl;
    }

    // i hate these guys
    cout << endl;
    cout << endl << "Now Showing Bench." << endl;
    for ( Player pl : bench ) {
        cout << pl.name << " " << pl.team << " (" << pl.position << ") " << pl.points << endl;
    }

    file.close();
    return 0;
}

