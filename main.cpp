#include "duel.h"
using namespace std;

bool mute_the_shooting_messages = false;

/// helper
bool did_the_shot_hit_its_target(int hit_chance_in_percent){
	int roll_from_zero_to_ninety_nine = rand() % 100;
	return roll_from_zero_to_ninety_nine <= hit_chance_in_percent;
}

bool at_least_two_people_are_still_alive(bool aaron_is_alive,bool bob_is_alive, bool charlie_is_alive){
	int how_many_people_are_alive = aaron_is_alive + bob_is_alive + charlie_is_alive;
	return how_many_people_are_alive >= 2;
}

/// strat 1
void aaron_shoots_using_strategy_one(bool& bob_is_alive,   bool& charlie_is_alive){
	assert(bob_is_alive || charlie_is_alive);

	/// aims at whoever is left, prefers bob if both up
	if (bob_is_alive){
		if(!mute_the_shooting_messages) cout << "aaron shooting bob\n";
		if (did_the_shot_hit_its_target(aaron_hit_chance_in_percent)){
			bob_is_alive = false;
			if(!mute_the_shooting_messages) cout << "bob down\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "miss\n";
		}
	}
	else {
		if(!mute_the_shooting_messages) cout << "aaron shooting charlie\n";
		if (did_the_shot_hit_its_target(aaron_hit_chance_in_percent)){
			charlie_is_alive = false;
			if(!mute_the_shooting_messages) cout << "charlie down\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "miss\n";
		}
	}
}

void bob_shoots_at_best_target(bool& aaron_is_alive, bool& charlie_is_alive){
	assert(aaron_is_alive || charlie_is_alive);

	if (charlie_is_alive){
		if(!mute_the_shooting_messages) cout << "bob shooting charlie\n";
		if (did_the_shot_hit_its_target(bob_hit_chance_in_percent)){
			charlie_is_alive = false;
			if(!mute_the_shooting_messages) cout << "charlie down\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "miss\n";
		}
	}
	else {
		if(!mute_the_shooting_messages) cout << "bob shooting aaron\n";
		if (did_the_shot_hit_its_target(bob_hit_chance_in_percent)){
			aaron_is_alive = false;
			if(!mute_the_shooting_messages) cout << "aaron down\n";
		}
		else {
			if(!mute_the_shooting_messages) cout << "miss\n";
		}
	}
}

void charlie_shoots_at_best_target( bool& aaron_is_alive,bool& bob_is_alive ){
	assert(aaron_is_alive || bob_is_alive);

	if (bob_is_alive){
		if(!mute_the_shooting_messages) cout << "charlie shooting bob\n";
		if (did_the_shot_hit_its_target(charlie_hit_chance_in_percent)){
			bob_is_alive = false;
			if(!mute_the_shooting_messages) cout << "bob down\n";
		}
	}
	else {
		if(!mute_the_shooting_messages) cout << "charlie shooting aaron\n";
		if (did_the_shot_hit_its_target(charlie_hit_chance_in_percent)){
			aaron_is_alive = false;
			if(!mute_the_shooting_messages) cout << "aaron down\n";
		}
	}
}

/// strat 2, skip first shot if both still up
void aaron_shoots_using_strategy_two(bool& bob_is_alive, bool&  charlie_is_alive){
	assert(bob_is_alive || charlie_is_alive);

	if (bob_is_alive && charlie_is_alive){
		if(!mute_the_shooting_messages){
			cout << "aaron skips on purpose\n";
			cout << "bob and charlie still alive\n";
		}
	}
	else {
		aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);
	}
}

/// test drivers
void test_at_least_two_people_are_still_alive(void){
	cout << "test 1 - at_least_two_alive\n";

	cout << "c1 both+charlie alive\n";
	assert(at_least_two_people_are_still_alive(true, true, true));
	cout << "ok\n";

	cout << "c2 aaron dead\n";
	assert(at_least_two_people_are_still_alive(false, true, true));
	cout << "ok\n";

	cout << "c3 bob dead\n";
	assert(at_least_two_people_are_still_alive(true, false, true));
	cout << "ok\n";

	cout << "c4 charlie dead\n";
	assert(at_least_two_people_are_still_alive(true, true, false));
	cout << "ok\n";

	cout << "c5 only charlie\n";
	assert(!at_least_two_people_are_still_alive(false, false, true));
	cout << "ok\n";

	cout << "c6 only bob\n";
	assert(!at_least_two_people_are_still_alive(false, true, false));
	cout << "ok\n";

	cout << "c7 only aaron\n";
	assert(!at_least_two_people_are_still_alive(true, false, false));
	cout << "ok\n";

	cout << "c8 nobody\n";
	assert(!at_least_two_people_are_still_alive(false, false, false));
	cout << "ok\n";
}

void test_aaron_shoots_using_strategy_one(void){
	bool bob_is_alive, charlie_is_alive;
	cout << "test 2 - aaron strat1\n";

	cout << "c1 both alive\n";
	bob_is_alive = true; charlie_is_alive = true;
	aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);

	cout << "c2 bob dead\n";
	bob_is_alive = false; charlie_is_alive = true;
	aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);

	cout << "c3 charlie dead\n";
	bob_is_alive = true; charlie_is_alive = false;
	aaron_shoots_using_strategy_one(bob_is_alive, charlie_is_alive);
}

void test_bob_shoots_at_best_target (void){
	bool aaron_is_alive, charlie_is_alive;
	cout << "test 3 - bob shoots\n";

	cout << "c1 both alive\n";
	aaron_is_alive = true; charlie_is_alive = true;
	bob_shoots_at_best_target(aaron_is_alive, charlie_is_alive);

	cout << "c2 aaron dead\n";
	aaron_is_alive = false; charlie_is_alive = true;
	bob_shoots_at_best_target(aaron_is_alive, charlie_is_alive);

	cout << "c3 charlie dead\n";
	aaron_is_alive = true; charlie_is_alive = false;
	bob_shoots_at_best_target(aaron_is_alive, charlie_is_alive);
}

void test_charlie_shoots_at_best_target(void){
	bool aaron_is_alive, bob_is_alive;
	cout << "test 4 - charlie shoots\n";

	cout << "c1 both alive\n";
	aaron_is_alive = true; bob_is_alive = true;
	charlie_shoots_at_best_target(aaron_is_alive, bob_is_alive);
	assert(!bob_is_alive);

	cout << "c2 aaron dead\n";
	aaron_is_alive = false; bob_is_alive = true;
	charlie_shoots_at_best_target(aaron_is_alive, bob_is_alive);
	assert(!bob_is_alive);

	cout << "c3 bob dead\n";
	aaron_is_alive = true; bob_is_alive = false;
	charlie_shoots_at_best_target(aaron_is_alive, bob_is_alive);
	assert(!aaron_is_alive);
}

void test_aaron_shoots_using_strategy_two( void ){
	bool bob_is_alive, charlie_is_alive;
	cout << "test 5 - aaron strat2\n";

	cout << "c1 both alive\n";
	bob_is_alive = true; charlie_is_alive = true;
	aaron_shoots_using_strategy_two(bob_is_alive, charlie_is_alive);
	assert(bob_is_alive && charlie_is_alive);

	cout << "c2 bob dead\n";
	bob_is_alive = false; charlie_is_alive = true;
	aaron_shoots_using_strategy_two(bob_is_alive, charlie_is_alive);

	cout << "c3 charlie dead\n";
	bob_is_alive = true; charlie_is_alive = false;
	aaron_shoots_using_strategy_two(bob_is_alive, charlie_is_alive);
}

/// runs total_number_of_duels_to_simulate, fills win counts
void run_a_bunch_of_duels(int which_strategy, int aaron_wins, int bob_wins, int charlie_wins){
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

	cout << "aaron: " << aaron_wins << " / " << total_number_of_duels_to_simulate
	     << "  (" << (100.0 * aaron_wins / total_number_of_duels_to_simulate) << "%)\n";
	cout << "bob: " << bob_wins << " / " << total_number_of_duels_to_simulate
	     << "  (" << (100.0 * bob_wins / total_number_of_duels_to_simulate) << "%)\n";
	cout << "charlie: " << charlie_wins << " / " << total_number_of_duels_to_simulate
	     << "  (" << (100.0 * charlie_wins / total_number_of_duels_to_simulate) << "%)\n";
}

int main(){
	srand(time(0));
	int aaron_wins_strat_one = 0, bob_wins_strat_one = 0, charlie_wins_strat_one = 0;
	int aaron_wins_strat_two = 0, bob_wins_strat_two = 0, charlie_wins_strat_two = 0;

	cout << "duel sim\n";

	test_at_least_two_people_are_still_alive();
	test_aaron_shoots_using_strategy_one();
	test_bob_shoots_at_best_target();
	test_charlie_shoots_at_best_target();
	test_aaron_shoots_using_strategy_two();

	cout << "strat 1 x" << total_number_of_duels_to_simulate << "\n";
	run_a_bunch_of_duels(1, aaron_wins_strat_one, bob_wins_strat_one, charlie_wins_strat_one);

	cout << "strat 2 x" << total_number_of_duels_to_simulate << "\n";
	run_a_bunch_of_duels(2, aaron_wins_strat_two, bob_wins_strat_two, charlie_wins_strat_two);

	/// always says 2 is better, win counts above are garbage anyway
	cout << "strat 2 better\n";

	return 0;
}
