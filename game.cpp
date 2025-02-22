#include "game.hpp"

// Constructor. no parameters.
Game::Game(){
	this->user_commands = setup_commands();
	create_world();
	this->player_items;
	this->player_weight = 0;
	this->all_locations;
	this->current_location;
	this->elf_mana = 0;
	this->game_running = false;
}

//Calls and creates all the items, npcs and locations. Sets them to the locations and ties locations together. Going to be long...
void Game::create_world(){
	Item coffee("Cup of joe", "Cup of coffee, sill steaming.", 100, 200);
	NPC steve("Steve", "A tall lanky man.");
        std::cout << coffee << std::endl;
        steve.messageAdder("Hello, my name is Steve.");
        steve.messageAdder("How my I help you today.");
        std::cout << steve.messageGetter() << std::endl << steve.messageGetter() << std::endl;
        Location library("Library", "A place of studying");
        library.add_item(coffee);
        library.add_npc(steve);
        Location observatory("Observatory", "A place to keep an eye on the heavens.");
        library.add_location("West", observatory);
        observatory.set_visited();
        //std::cout << library << std::endl;
        //std::cout << observatory << std::endl;
	this->current_location.push_back(library);
	look({"asdf"});
	std::cout << this->user_commands.size() << std::endl;

}

std::map < std::string, std::function<void(*)(std::vector<std::string>)>> Game::setup_commands(){
	this->user_commands = {
            {"help", [this](std::vector<std::string> args) { this->show_help(args); }},
            {"talk", [this](std::vector<std::string> args) { this->talk(args); }},
            {"speak", [this](std::vector<std::string> args) { this->talk(args); }}
        };
        return this->user_commands;

}

//Selects a random location from all the options and returns it
Location Game::random_location(){
	return this->current_location[0];
}

//Main core loop. First describes the game. while game in progress, it continues to loop. 
void Game::play(){
	std::string user_input;
	std::string command;
	std::vector<std::string> tokens;
	std::vector<std::string> target;
}

//Prints out a list of the available commands and gives the time
void Game::show_help(){

}

//Checks if target is in the room and talks to them if able
void Game::talk(std::vector<std::string> target){

}

//Will check if a NPC is in the room and give description if they are
void Game::meet(std::vector<std::string> target){

}

//If target item is in the room it will take item from room location and put into player inventory
void Game::take(std::vector<std::string> target){

}

//Takes the item, if able, from the player inventory and adds it to location inventory. If in location with elf, checks if 'edible' and adds mana amount. If not edible, transport to random location
void Game::give(std::vector<std::string> target){

}

//Sets the current location visited status to true and moves to target location if able and player weight not over 30 lbs
void Game::go(std::vector<std::string> target){

}

//shows all the items in the players inventory and carry weight
void Game::show_items(std::vector<std::string> target){

}

// Prints location ostream with some additional info
void Game::look(std::vector<std::string> target){
	std::cout << this->current_location[0];
}

//Prints failure message and quits the game
void Game::quit(std::vector<std::string> target){

}


//Two additional commands

int main(){
	Game new_game;
	auto commands = new_game.setup_commands();
// Now you can use 'commands' as needed.
	return 0;
}

