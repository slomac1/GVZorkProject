#ifndef CLASS_GAME
#define CLASS_GAME

#include <functional>
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <sstream>
#include <random>
#include "item.hpp"
#include "npc.hpp"
#include "location.hpp"

class Game{
	private:
		std::map < std::string, std::function<void(std::vector<std::string>)>> user_commands;
		std::vector<Item> player_items;
		int player_weight;
		std::vector<Location> all_locations;
		std::vector<Location*> current_location;
		int elf_mana;
		bool game_running;

	public:
		Game();

		void create_world();

		std::map < std::string, std::function<void(std::vector<std::string>)>>& setup_commands();
		
		Location* random_location();
		
		void play();

		void show_help(std::vector<std::string> target);

		void talk(std::vector<std::string> target);

		void meet(std::vector<std::string> target);

		void take(std::vector<std::string> target);

		void give(std::vector<std::string> target);

		void go(std::vector<std::string> target);

		void show_items(std::vector<std::string> target);

		void look(std::vector<std::string> target);

		void quit(std::vector<std::string> target);

		//Two additional commands
	
};
#endif
