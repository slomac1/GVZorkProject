#ifndef CLASS_GAME
#define CLASS_GAME

#include <functional>
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <sstream>
#include <random>
#include <ctime>
#include "item.hpp"
#include "npc.hpp"
#include "location.hpp"

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

class Game{
	private:
		std::map < std::string, std::function<void(std::vector<std::string>)>> user_commands;
		std::vector<Item> player_items;
		int player_weight;
		std::vector<Location> town_locations;
		std::vector<Location> tower_locations;
		std::vector<Location> outer_locations;
		Location* current_location;
		int elf_mana;
		bool game_running;
		bool bandit_alive;
		int cave_actions;

	public:
		Game();

		void create_world();

		std::map < std::string, std::function<void(std::vector<std::string>)>>& setup_commands();
		
		Location* random_location();
		
		void play();

		void show_help(std::vector<std::string> target);

		void meet(std::vector<std::string> target);

		void take(std::vector<std::string> target);

		void give(std::vector<std::string> target);

		void go(std::vector<std::string> target);

		void show_items(std::vector<std::string> target);

		void look(std::vector<std::string> target);

		void quit(std::vector<std::string> target);

		void open_chest(std::vector<std::string> target);

		void break_item(std::vector<std::string> target);	

		void read(std::vector<std::string> target);
};
#endif
