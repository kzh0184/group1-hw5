#ifndef DUEL_H
#define DUEL_H

#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

/// constants
const int  total_number_of_duels_to_simulate   = 10000;
const int  aaron_hit_chance_in_percent =33;
const int   bob_hit_chance_in_percent = 50;
const int charlie_hit_chance_in_percent  =  100;
const int  number_of_shots_per_hit_rate_test = 1000;

/// required funcs
bool at_least_two_people_are_still_alive(bool aaron_is_alive,bool bob_is_alive, bool charlie_is_alive);
void aaron_shoots_using_strategy_one(bool& bob_is_alive,   bool& charlie_is_alive);
void bob_shoots_at_best_target(bool& aaron_is_alive, bool& charlie_is_alive);
void charlie_shoots_at_best_target( bool& aaron_is_alive,bool& bob_is_alive );
void aaron_shoots_using_strategy_two(bool& bob_is_alive, bool&  charlie_is_alive);

/// test drivers
void test_at_least_two_people_are_still_alive(void);
void test_aaron_shoots_using_strategy_one(void);
void test_bob_shoots_at_best_target (void);
void test_charlie_shoots_at_best_target(void);
void test_aaron_shoots_using_strategy_two( void );

/// helper, true if the shot lands
bool did_the_shot_hit_its_target(int hit_chance_in_percent);

#endif
