#include "game.hpp"

// Constructor. no parameters.
Game::Game(){
	this->user_commands = setup_commands();
	create_world();
	this->player_items;
	this->player_weight = 0;
	this->all_locations;
	this->current_location.push_back(random_location());
	this->elf_mana = 0;
	this->game_running = true;
	this->bandit_alive = true;
	this->cave_actions = 0;
}

//Calls and creates all the items, npcs and locations. Sets them to the locations and ties locations together. Going to be long...
void Game::create_world(){
	// Woods(story start, White Crystal)
	

	// Outside City Walls(Brambling Woods(Green Crystal), Rivers Edge, Small Cave, Log Cabin)
	

	// Town Center(Tavern, Road, Alley, Basement(Red Crystal))
	

	// Magical Tower(Observatory(Blue Crystal), Library, Alchemy Room, Hall)
	 


	Item lrg_mana("Large_mana_potion", "A large bulbous glass bottle of blue liquid", 100, .5, false);
	Item chest1("Chest", "A fairly large chest that looks like it may hold some fortune", 0, 500, false);
	chest1.add_item(lrg_mana);
	Item coffee("Coffee", "Cup of coffee, sill steaming.", 100, 200, true);
	NPC steve("Steve", "A tall lanky man.");
        steve.messageAdder("Hello, my name is Steve.");
        steve.messageAdder("How my I help you today.");
	steve.messageAdder("Just a third thing to say.");
	Location library("Library", "A place of studying");
        this->all_locations.push_back(library);
        this->all_locations[0].add_item(coffee);
	this->all_locations[0].add_item(chest1);
        this->all_locations[0].add_npc(steve);
	Location observatory("Observatory", "A place to keep an eye on the heavens.");
        this->all_locations.push_back(observatory);
        this->all_locations[0].add_location("West", this->all_locations[1]);
	this->all_locations[1].add_location("East", this->all_locations[0]);
	//this->current_location.push_back(&this->all_locations[0]);
}

std::map < std::string, std::function<void(std::vector<std::string>)>>& Game::setup_commands(){
	// Function form pulled from ChatGPT
	this->user_commands = {
            {"?", [this](std::vector<std::string> args) { this->show_help(args); }},
            {"help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"show_help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"speak_with", [this](std::vector<std::string> args) { this->talk(args); }},
            {"talk", [this](std::vector<std::string> args) { this->talk(args); }},
            {"speak", [this](std::vector<std::string> args) { this->talk(args); }},
	    {"meet", [this](std::vector<std::string> args) { this->meet(args); }},
	    {"take", [this](std::vector<std::string> args) { this->take(args); }},
	    {"grab", [this](std::vector<std::string> args) { this->take(args); }},
	    {"give", [this](std::vector<std::string> args) { this->give(args); }},
	    {"drop", [this](std::vector<std::string> args) { this->give(args); }},
	    {"set_down", [this](std::vector<std::string> args) { this->give(args); }},
	    {"go", [this](std::vector<std::string> args) { this->go(args); }},
	    {"move", [this](std::vector<std::string> args) { this->go(args); }},
	    {"walk", [this](std::vector<std::string> args) { this->go(args); }},
	    {"inventory", [this](std::vector<std::string> args) { this->show_items(args); }},
	    {"bag", [this](std::vector<std::string> args) { this->show_items(args); }},
	    {"show_items", [this](std::vector<std::string> args) { this->show_items(args); }},
	    {"look", [this](std::vector<std::string> args) { this->look(args); }},
	    {"observe", [this](std::vector<std::string> args) { this->look(args); }},
	    {"open", [this](std::vector<std::string> args) { this->open_chest(args); }},
	    {"loot", [this](std::vector<std::string> args) { this->open_chest(args); }},
	    {"break", [this](std::vector<std::string> args) { this->break_item(args); }},
	    {"smash", [this](std::vector<std::string> args) { this->break_item(args); }},
	    {"throw", [this](std::vector<std::string> args) { this->break_item(args); }},
	    {"read", [this](std::vector<std::string> args) { this->read(args); }},
	    {"quit", [this](std::vector<std::string> args) { this->quit(args); }},
	};
        return this->user_commands;

}

//Selects a random location from all the options and returns it
Location* Game::random_location(){
	Location* location = &this->all_locations[rand() % this->all_locations.size()];
	return location;
}

//Main core loop. First describes the game. while game in progress, it continues to loop. 
void Game::play(){
	while(this->game_running == true){
		std::string user_input;
        	std::string command;
        	std::vector<std::string> tokens = {""};
        	std::cout << std::endl << BLUE << "What is you command: " << RESET;
        	std::getline(std::cin, user_input);
		std::cout << std::endl;
        	char space = ' ';
        	int x = 0;
        	int i;
		for(i = 0; i < user_input.length(); ++i){
			if(user_input.at(i) == space){
				if(command.length() == 0){
					command = user_input.substr(x, i);
					x = i + 1;
				}
				else{
					tokens.push_back(user_input.substr(x, i - x));
					x = i + 1;
				}
			}
			else if(i == (user_input.length() - 1)){
				if(command.length() == 0){
					command = user_input.substr(x, i + 1);
				}
				else{
					tokens.push_back(user_input.substr(x, i - x + 1));
				}
			}
		}
		if(this->user_commands.count(command) > 0){
			std::string cave = "Cave";
			if(this->current_location[0]->getName() == cave){
				this->cave_actions += 1;
			}
			this->user_commands[command](tokens);
			if(this->cave_actions > 2 && this->bandit_alive == true){
                		quit({""});
        		}
		}
		else{
			std::cout << "Invalid command" << std::endl;
		}
	}
}

//Prints out a list of the available commands and gives the time
void Game::show_help(std::vector<std::string> target){
	std::time_t result = std::time(nullptr);
	std::cout << "Current date and time: " << std::asctime(std::localtime(&result));
	std::cout << "Try using one of these commands:" << std::endl;
	for(const auto& key : this->user_commands){
		std::cout << "  - " << key.first << std::endl;
	}
}
//Checks if target is in the room and talks to them if able
void Game::talk(std::vector<std::string> target){
	auto& npc_list = this->current_location[0]->get_npc();
	for(int i = 0; i < target.size(); ++i){
		for(int j = 0; j < npc_list.size(); ++j){
			if(target[i] == npc_list[j].getName()){
				std::cout << npc_list[j].messageGetter() << std::endl;
				return;
			}
		}
	}
	
	std::cout << "That NPC does not appear to be in this location." << std::endl;
}

//Will check if a NPC is in the room and give description if they are
void Game::meet(std::vector<std::string> target){
	auto& npc_list = this->current_location[0]->get_npc();
        for(int i = 0; i < target.size(); ++i){
                for(int j = 0; j < npc_list.size(); ++j){
                        if(target[i] == npc_list[j].getName()){
                                std::cout << npc_list[j] << std::endl;
                                return;
                        }
                }
        }

	std::cout << "That NPC does not appear to be in this location." << std::endl;
}

//If target item is in the room it will take item from room location and put into player inventory
void Game::take(std::vector<std::string> target){
	auto& item_list = this->current_location[0]->get_items();
	for(int i = 0; i < target.size(); ++i){
		for(int j = 0; j < item_list.size(); ++j){
			if(target[i] == item_list[j].getName()){
				if(item_list[j].getWeight() > 499){
					std::cout << "Item is either too heavy to pick up or seems to be magically bound to the room." << std::endl;
					return;
				}
				this->player_items.push_back(item_list[j]);
				this->current_location[0]->remove_item(j);
				this->player_weight += item_list[j].getWeight();
				return;
			}
		}
	}
	std::cout << "Item does not exist in this location. Try another command." << std::endl;

}

//Takes the item, if able, from the player inventory and adds it to location inventory. If in location with elf, checks if 'edible' and adds mana amount. If not edible, transport to random location
void Game::give(std::vector<std::string> target){
	for(int i = 0; i < target.size(); ++i){
		for(int j = 0; j < this->player_items.size(); ++j){
			if(target[i] == this->player_items[j].getName()){
				this->player_weight -= this->player_items[j].getWeight();
				this->current_location[0]->add_item(this->player_items[j]);
				this->player_items.erase(this->player_items.begin() + j);
			}
		}
	}
}

//Sets the current location visited status to true and moves to target location if able and player weight not over 30 lbs
void Game::go(std::vector<std::string> target){
	this->current_location[0]->set_visited();
	if(this->player_weight > 30){
		std::cout << "You are carrying too much weight and are unable to move." << std::endl;
		return;
	}
	for(int i = 0; i < target.size(); ++i){
		if(this->current_location[0]->get_locations().count(target[i])){
			this->current_location[0] = &this->current_location[0]->get_locations().at(target[i]).get();
                	return;
	 	}		
        }	
}

//shows all the items in the players inventory and carry weight
void Game::show_items(std::vector<std::string> target){
	for(int i = 0; i < this->player_items.size(); ++i){
		std::cout << "You are carrying the following items:" << std::endl << \
		" - " << this->player_items[i] << std::endl << \
		"Total inventory weight: " << this->player_weight << std::endl;
	}
}

// Prints location ostream with some additional info
void Game::look(std::vector<std::string> target){
	std::cout << *this->current_location[0];
}

//Prints failure message and quits the game
void Game::quit(std::vector<std::string> target){
	if(this->cave_actions == 3){
		// Different fail message
	}
	else{
		std::cout << RED << "You failed to find enough mana to bring to the Elf. " << \
			"Due to his weakened state he was killed while trying to " << \
			"defend the GV campus from the bandit invasion. The bandits " << \
			"successfully invaded and destroyed the school in the proccess." << RESET << std::endl;
	}	
	this->game_running = false;
}

//First additional command. Open chest
void Game::open_chest(std::vector<std::string> target){
	std::string goal = "Chest";
	auto& item_list = this->current_location[0]->get_items();
	for(int i = 0; i < target.size(); ++i){
		for(int j = 0; j < item_list.size(); ++j){
			if(target[i + 1] == item_list[j].getName()){
				if(target[i + 1] == goal){
					if(item_list[j].get_items().size() == 0){
						std::cout << "You opened the chest, but it is empty." << std::endl;
						return;
					}
					else{
						std::cout << "You opened the chest and found the following items:" << std::endl;
						for(int k = item_list[j].get_items().size() - 1; k > -1; --k){
							this->player_items.push_back(item_list[j].get_items()[k]);
							std::cout << "  - " << item_list[j].get_items()[k].getName() << std::endl;
							item_list[j].remove_item(k);
						}
						return;
					}
				}
				else{
					std::cout << "You cannot open that" << std::endl;
        				return;
				}
			}
		}
		std::cout << "There is no chest in this location to open." << std::endl;
		return;
	}
}

//Second additional command. Break item
void Game::break_item(std::vector<std::string> target){

}

void Game::read(std::vector<std::string> target){

}

int main(){
	Game game;
	game.play();
	return 0;
}
