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
}

//Calls and creates all the items, npcs and locations. Sets them to the locations and ties locations together. Going to be long...
void Game::create_world(){
	Item coffee("Coffee", "Cup of coffee, sill steaming.", 100, 200);
	NPC steve("Steve", "A tall lanky man.");
        steve.messageAdder("Hello, my name is Steve.");
        steve.messageAdder("How my I help you today.");
	steve.messageAdder("Just a third thing to say.");
	Location library("Library", "A place of studying");
        this->all_locations.push_back(library);
        this->all_locations[0].add_item(coffee);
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
            {"speak_with", [this](std::vector<std::string> args) { this->talk(args); }},
            {"talk", [this](std::vector<std::string> args) { this->talk(args); }},
            {"speak", [this](std::vector<std::string> args) { this->talk(args); }},
	    {"quit", [this](std::vector<std::string> args) { this->quit(args); }},
	    {"look", [this](std::vector<std::string> args) { this->look(args); }},
	    {"show_help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"?", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"take", [this](std::vector<std::string> args) { this->take(args); }},
	    {"inventory", [this](std::vector<std::string> args) { this->show_items(args); }},
	    {"meet", [this](std::vector<std::string> args) { this->meet(args); }},
	    {"go", [this](std::vector<std::string> args) { this->go(args); }},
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
        	std::cout << "What is you command: ";
        	std::getline(std::cin, user_input);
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
			this->user_commands[command](tokens);
		}
		else{
			std::cout << "Invalid command" << std::endl;
		}
	}
}

//Prints out a list of the available commands and gives the time
void Game::show_help(std::vector<std::string> target){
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
	
	std::cout << "That NPC is not in this location" << std::endl;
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
}

//If target item is in the room it will take item from room location and put into player inventory
void Game::take(std::vector<std::string> target){
	auto& item_list = this->current_location[0]->get_items();
	for(int i = 0; i < target.size(); ++i){
		for(int j = 0; j < item_list.size(); ++j){
			if(target[i] == item_list[j].getName()){
				this->player_items.push_back(item_list[j]);
				this->current_location[0]->remove_item(j);
				return;
			}
		}
	}
	std::cout << "Item does not exist in this location. Try another command." << std::endl;

}

//Takes the item, if able, from the player inventory and adds it to location inventory. If in location with elf, checks if 'edible' and adds mana amount. If not edible, transport to random location
void Game::give(std::vector<std::string> target){

}

//Sets the current location visited status to true and moves to target location if able and player weight not over 30 lbs
void Game::go(std::vector<std::string> target){
	for(int i = 0; i < target.size(); ++i){
		if(this->current_location[0]->get_locations().count(target[i])){
			this->current_location[0]->set_visited();
			this->current_location[0] = &this->current_location[0]->get_locations().at(target[i]).get();
                	return;
	 	}		
        }	
}

//shows all the items in the players inventory and carry weight
void Game::show_items(std::vector<std::string> target){
	for(int i = 0; i < this->player_items.size(); ++i){
		std::cout << "You are carrying the following items:" << std::endl;
		std::cout << " - " << this->player_items[i] << std::endl;
	}
}

// Prints location ostream with some additional info
void Game::look(std::vector<std::string> target){
	std::cout << *this->current_location[0];
}

//Prints failure message and quits the game
void Game::quit(std::vector<std::string> target){
	this->game_running = false;
}


//Two additional commands

int main(){
	Game game;
	game.play();
	return 0;
}
