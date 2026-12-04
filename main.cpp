#include "duel.h"
using namespace std;

/// helper
bool did_the_shot_hit_its_target(int hit_chance_in_percent){
	/// TODO
	return false;
}

/// required funcs
bool at_least_two_people_are_still_alive(bool aaron_is_alive,bool bob_is_alive, bool charlie_is_alive){
	int how_many_people_are_alive = aaron_is_alive + bob_is_alive + charlie_is_alive;
	return how_many_people_are_alive >= 2;
}

void aaron_shoots_using_strategy_one(bool& bob_is_alive,   bool& charlie_is_alive){
	/// TODO
}

void bob_shoots_at_best_target(bool& aaron_is_alive, bool& charlie_is_alive){
	/// TODO
}

void charlie_shoots_at_best_target( bool& aaron_is_alive,bool& bob_is_alive ){
	/// TODO
}

void aaron_shoots_using_strategy_two(bool& bob_is_alive, bool&  charlie_is_alive){
	/// TODO
}

/// test drivers
void test_at_least_two_people_are_still_alive(void){
	cout << "Unit Testing 1: Function - at_least_two_alive()\n";
	/// TODO cases 1-8
}

void test_aaron_shoots_using_strategy_one(void){
	/// TODO
}

void test_bob_shoots_at_best_target (void){
	/// TODO
}

void test_charlie_shoots_at_best_target(void){
	/// TODO
}

void test_aaron_shoots_using_strategy_two( void ){
	/// TODO
}

int main(){
	srand(time(0));
	cout << "*** Welcome to Xiao Qin's Duel Simulator ***\n";

	test_at_least_two_people_are_still_alive();
	test_aaron_shoots_using_strategy_one();
	test_bob_shoots_at_best_target();
	test_charlie_shoots_at_best_target();
	test_aaron_shoots_using_strategy_two();

	/// TODO strategy 1 loop
	/// TODO strategy 2 loop
	/// TODO print which one is better

	return 0;
}
