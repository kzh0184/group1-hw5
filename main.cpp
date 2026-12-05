#include "duel.h"
using namespace std;

bool mute_the_shooting_messages = false;

/// helper
bool did_the_shot_hit_its_target(int hit_chance_in_percent){
	int roll_from_zero_to_ninety_nine = rand() % 100;
	return roll_from_zero_to_ninety_nine < hit_chance_in_percent;
}

bool at_least_two_people_are_still_alive(bool aaron_is_alive,bool bob_is_alive, bool charlie_is_alive){
	int how_many_people_are_alive = aaron_is_alive + bob_is_alive + charlie_is_alive;
	return how_many_people_are_alive >= 2;
}

/// strat 1, always shoot at best shooter still up
void aaron_shoots_using_strategy_one(bool& bob_is_alive,   bool& charlie_is_alive){
	assert(bob_is_alive || charlie_is_alive);

	if (charlie_is_alive){
		if(!mute_the_shooting_messages) cout << "Aaron is shooting at Charlie\n";
		if (did_the_shot_hit_its_target(aaron_hit_chance_in_percent)){
			charlie_is_alive = false;
			if(!mute_the_shooting_messages) cout << "Charlie is dead.\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "Aaron misses.\n";
		}
	}
	else {
		if(!mute_the_shooting_messages) cout << "Aaron is shooting at Bob\n";
		if (did_the_shot_hit_its_target(aaron_hit_chance_in_percent)){
			bob_is_alive = false;
			if(!mute_the_shooting_messages) cout << "Bob is dead.\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "Aaron misses.\n";
		}
	}
}

void bob_shoots_at_best_target(bool& aaron_is_alive, bool& charlie_is_alive){
	assert(aaron_is_alive || charlie_is_alive);

	if (charlie_is_alive){
		if(!mute_the_shooting_messages) cout << "Bob is shooting at Charlie\n";
		if (did_the_shot_hit_its_target(bob_hit_chance_in_percent)){
			charlie_is_alive = false;
			if(!mute_the_shooting_messages) cout << "Charlie is dead.\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "Bob misses.\n";
		}
	}
	else {
		if(!mute_the_shooting_messages) cout << "Bob is shooting at Aaron\n";
		if (did_the_shot_hit_its_target(bob_hit_chance_in_percent)){
			aaron_is_alive = false;
			if(!mute_the_shooting_messages) cout << "Aaron is dead.\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "Bob misses.\n";
		}
	}
}

void charlie_shoots_at_best_target( bool& aaron_is_alive,bool& bob_is_alive ){
	assert(aaron_is_alive || bob_is_alive);

	if (bob_is_alive){
		if(!mute_the_shooting_messages) cout << "Charlie is shooting at Bob\n";
		if (did_the_shot_hit_its_target(charlie_hit_chance_in_percent)){
			bob_is_alive = false;
			if(!mute_the_shooting_messages) cout << "Bob is dead.\n";
		}
	}
	else {
		if(!mute_the_shooting_messages) cout << "Charlie is shooting at Aaron\n";
		if (did_the_shot_hit_its_target(charlie_hit_chance_in_percent)){
			aaron_is_alive = false;
			if(!mute_the_shooting_messages) cout << "Aaron is dead.\n";
		}
	}
}

/// strat 2, skip first shot if both still up
void aaron_shoots_using_strategy_two(bool& bob_is_alive, bool&  charlie_is_alive){
	assert(bob_is_alive || charlie_is_alive);

	if (bob_is_alive && charlie_is_alive){
		if(!mute_the_shooting_messages){
			cout << "Aaron intentionally misses his first shot\n";
			cout << "Both Bob and Charlie are alive.\n";
		}
	}
	else {
		aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);
	}
}

/// test drivers
void test_at_least_two_people_are_still_alive(void){
	cout << "Unit Testing 1: Function - at_least_two_alive()\n";

	cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
	assert(true == at_least_two_people_are_still_alive(true, true, true));
	cout << "Case passed ...\n";

	cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
	assert(true == at_least_two_people_are_still_alive(false, true, true));
	cout << "Case passed ...\n";

	cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
	assert(true == at_least_two_people_are_still_alive(true, false, true));
	cout << "Case passed ...\n";

	cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
	assert(true == at_least_two_people_are_still_alive(true, true, false));
	cout << "Case passed ...\n";

	cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
	assert(false == at_least_two_people_are_still_alive(false, false, true));
	cout << "Case passed ...\n";

	cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
	assert(false == at_least_two_people_are_still_alive(false, true, false));
	cout << "Case passed ...\n";

	cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
	assert(false == at_least_two_people_are_still_alive(true, false, false));
	cout << "Case passed ...\n";

	cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
	assert(false == at_least_two_people_are_still_alive(false, false, false));
	cout << "Case passed ...\n";
}

void test_aaron_shoots_using_strategy_one(void){
	bool bob_is_alive, charlie_is_alive;
	cout << "Unit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";

	cout << "Case 1: Bob alive, Charlie alive\n";
	bob_is_alive = true; charlie_is_alive = true;
	aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);
	assert(bob_is_alive == true);

	cout << "Case 2: Bob dead, Charlie alive\n";
	bob_is_alive = false; charlie_is_alive = true;
	aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);
	assert(bob_is_alive == false);

	cout << "Case 3: Bob alive, Charlie dead\n";
	bob_is_alive = true; charlie_is_alive = false;
	aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);
	assert(charlie_is_alive == false);
}

void test_bob_shoots_at_best_target (void){
	bool aaron_is_alive, charlie_is_alive;
	cout << "Unit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";

	cout << "Case 1: Aaron alive, Charlie alive\n";
	aaron_is_alive = true; charlie_is_alive = true;
	bob_shoots_at_best_target(aaron_is_alive, charlie_is_alive);
	assert(aaron_is_alive == true);

	cout << "Case 2: Aaron dead, Charlie alive\n";
	aaron_is_alive = false; charlie_is_alive = true;
	bob_shoots_at_best_target(aaron_is_alive, charlie_is_alive);
	assert(aaron_is_alive == false);

	cout << "Case 3: Aaron alive, Charlie dead\n";
	aaron_is_alive = true; charlie_is_alive = false;
	bob_shoots_at_best_target(aaron_is_alive, charlie_is_alive);
	assert(charlie_is_alive == false);
}

void test_charlie_shoots_at_best_target(void){
	bool aaron_is_alive, bob_is_alive;
	cout << "Unit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";

	cout << "Case 1: Aaron alive, Bob alive\n";
	aaron_is_alive = true; bob_is_alive = true;
	charlie_shoots_at_best_target(aaron_is_alive, bob_is_alive);
	assert(aaron_is_alive == true && bob_is_alive == false);

	cout << "Case 2: Aaron dead, Bob alive\n";
	aaron_is_alive = false; bob_is_alive = true;
	charlie_shoots_at_best_target(aaron_is_alive, bob_is_alive);
	assert(aaron_is_alive == false && bob_is_alive == false);

	cout << "Case 3: Aaron alive, Bob dead\n";
	aaron_is_alive = true; bob_is_alive = false;
	charlie_shoots_at_best_target(aaron_is_alive, bob_is_alive);
	assert(aaron_is_alive == false && bob_is_alive == false);
}

void test_aaron_shoots_using_strategy_two( void ){
	bool bob_is_alive, charlie_is_alive;
	cout << "Unit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";

	cout << "Case 1: Bob alive, Charlie alive\n";
	bob_is_alive = true; charlie_is_alive = true;
	aaron_shoots_using_strategy_two(bob_is_alive, charlie_is_alive);
	assert(bob_is_alive == true && charlie_is_alive == true);

	cout << "Case 2: Bob dead, Charlie alive\n";
	bob_is_alive = false; charlie_is_alive = true;
	aaron_shoots_using_strategy_two(bob_is_alive, charlie_is_alive);
	assert(bob_is_alive == false);

	cout << "Case 3: Bob alive, Charlie dead\n";
	bob_is_alive = true; charlie_is_alive = false;
	aaron_shoots_using_strategy_two(bob_is_alive, charlie_is_alive);
	assert(charlie_is_alive == false);
}

/// runs total_number_of_duels_to_simulate, fills win counts
void run_a_bunch_of_duels(int which_strategy, int& aaron_wins, int& bob_wins, int& charlie_wins){
	mute_the_shooting_messages = true;
	aaron_wins = 0;
	bob_wins = 0;
	charlie_wins = 0;

	for (int duel_number = 0; duel_number < total_number_of_duels_to_simulate; duel_number++){
		bool aaron_is_alive = true;
		bool bob_is_alive = true;
		bool charlie_is_alive = true;

		while (at_least_two_people_are_still_alive(aaron_is_alive, bob_is_alive, charlie_is_alive)){
			if (aaron_is_alive){
				if (which_strategy == 1)
					aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);
				else
					aaron_shoots_using_strategy_two(bob_is_alive, charlie_is_alive);
			}
			if (bob_is_alive)
				bob_shoots_at_best_target(aaron_is_alive, charlie_is_alive);
			if (charlie_is_alive)
				charlie_shoots_at_best_target(aaron_is_alive, bob_is_alive);
		}

		if (aaron_is_alive) aaron_wins++;
		else if (bob_is_alive) bob_wins++;
		else charlie_wins++;
	}

	mute_the_shooting_messages = false;

	cout << "Aaron won " << aaron_wins << "/" << total_number_of_duels_to_simulate
	     << " duels or " << (100.0 * aaron_wins / total_number_of_duels_to_simulate) << "%\n";
	cout << "Bob won " << bob_wins << "/" << total_number_of_duels_to_simulate
	     << " duels or " << (100.0 * bob_wins / total_number_of_duels_to_simulate) << "%\n";
	cout << "Charlie won " << charlie_wins << "/" << total_number_of_duels_to_simulate
	     << " duels or " << (100.0 * charlie_wins / total_number_of_duels_to_simulate) << "%\n";
}

int main(){
	srand(time(0));
	int aaron_wins_strat_one = 0, bob_wins_strat_one = 0, charlie_wins_strat_one = 0;
	int aaron_wins_strat_two = 0, bob_wins_strat_two = 0, charlie_wins_strat_two = 0;

	cout << "*** Welcome to Xiao Qin's Duel Simulator ***\n";

	test_at_least_two_people_are_still_alive();
	test_aaron_shoots_using_strategy_one();
	test_bob_shoots_at_best_target();
	test_charlie_shoots_at_best_target();
	test_aaron_shoots_using_strategy_two();

	cout << "Ready to test strategy 1 (run " << total_number_of_duels_to_simulate << " times):\n";
	run_a_bunch_of_duels(1, aaron_wins_strat_one, bob_wins_strat_one, charlie_wins_strat_one);

	cout << "Ready to test strategy 2 (run " << total_number_of_duels_to_simulate << " times):\n";
	run_a_bunch_of_duels(2, aaron_wins_strat_two, bob_wins_strat_two, charlie_wins_strat_two);

	if (aaron_wins_strat_two > aaron_wins_strat_one)
		cout << "Strategy 2 is better than strategy 1.\n";
	else
		cout << "Strategy 1 is better than strategy 2.\n";

	return 0;
}
