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
	//Each of these items will be getting used multiple times, so setting them up now.
	Item small_mana ("Small_mana_potion", "A small bottle filled with swirling blue liquid.", 50, 1, false);
	Item med_mana ("Medium_mana_potion", "A bottle filled with swirling blue liquid.", 100, 1, false);
	Item lrg_mana ("Large_mana_potion", "A small bottle filled with swirling blue liquid.", 250, 1, false);
	Item white_crystal("White_crystal", "A jagged white crystal, it is emananating a magical glow.", 0, 1, true);
	Item green_crystal("Green_crystal", "A jagged green crystal, it is emananating a magical glow.", 0, 1, true);
	Item blue_crystal("Blue_crystal", "A jagged blue crystal, it is emananating a magical glow.", 0, 1, true);
	Item red_crystal("Red_crystal", "A jagged red crystal, it is emananating a magical glow.", 0, 1, true);
	
	// Woods(story start, White Crystal)
	Location start("Grand Ravines Park", "Woods behind GV campus.");
	NPC elf("Elf", "it's just an elf.");
	start.add_npc(elf);	
	this->all_locations.push_back(start);

	// Outside City Walls(Brambling Woods(Green Crystal), Rivers Edge, Small Cave, Log Cabin)
	Location woods("Woods", "Dark place, tall thick trees that block out the sun.");
	woods.add_item(small_mana);
	woods.add_item(white_crystal);
	this->all_locations.push_back(woods);
	
	Location river("River bank", "The West bank of a river that seemingly cuts the thick forrest in half. It goes as far as the eye can see.");
	Item jug("Water_jug", "A small jug, meant to carry water. Seems to be intact.", 0, 1, true);
	Item iron_key("Iron_key", "An old iron key, someone must've been trying to hide it.", 0, .5, false);
	jug.add_item(iron_key);
	river.add_item(jug);
	this->all_locations.push_back(river);

	Location cabin("Abandoned cabin", "What was once a nice coozy home is now tattered. Filled with rotten wood and rodents.");
	Item old_chest("Chest", "A chest that has been sitting around as long as the house is, the fact it still requires a key is remarkable.", 0, 500, false);
	old_chest.add_item(green_crystal);
	old_chest.add_item(blue_crystal);
	old_chest.add_item(red_crystal);
	cabin.add_item(old_chest);
	this->all_locations.push_back(cabin);

	Location cave("Small_cave", "A small cave sitting to the north of the woods exit by the river. A faint glow comes from within.");
	NPC bandit_leader("Sirref", "A very large orc, covered in armor and stolen goods from head to toe.");
	bandit_leader.messageAdder("How did you find us?");
	bandit_leader.messageAdder("This will be your only warning, leave now");
	bandit_leader.messageAdder("Wow, you didn't leave. Either your brave or stupid. This time though, if you do not leave you will die");
	bandit_leader.messageAdder("Suit yourself, get em' boys");
	cave.add_npc(bandit_leader);
	Item iron_chest("Chest", "A very large chest, probably holding the bandit's spoils from their latest pillaging.", 0, 500, false);
	Item teleportation_book("Study_of_Teleportation", "A blue book, with what appears to be diamond accents. What would the bandits want with this?", 0, 500, false);
	iron_chest.add_item(lrg_mana);
	iron_chest.add_item(teleportation_book);
	cave.add_item(iron_chest);
	this->all_locations.push_back(cave);
	
	this->all_locations[1].add_location("East", this->all_locations[2]);
	this->all_locations[2].add_location("West", this->all_locations[1]);
	this->all_locations[2].add_location("South", this->all_locations[3]);
	this->all_locations[2].add_location("North", this->all_locations[4]);
	this->all_locations[3].add_location("West", this->all_locations[2]);
	this->all_locations[4].add_location("South", this->all_locations[2]);
	for(auto location : this->all_locations){
		std::cout << sizeof(location) << std::endl;
	}
	
	// Town Center(Tavern, Road, Alley, Basement(Red Crystal))
	Location tavern("Quinn's Tavern", "Like something pulled out of a fantasy book. A tavern filled with creatures of all sorts, many of which in the same red as the bandits from earlier.");
	NPC quinn("Quinn", "The tavern keeper. Currently chatting away with patrons and serving beverages at the bar.");
	quinn.messageAdder("Good evenings traveler, is there anything I can get for you?");
	quinn.messageAdder("Ah, so you're not from around these parts. A couple pieces of advice for you.");
	quinn.messageAdder("First, this town isn't exactly the safest of places. It is currently being ran by the Cardinal Bandits.");
	quinn.messageAdder("Yes, I know. Not the most creative of folks they are. But be careful trusting anyone that is wearing red, even the guards.");
	quinn.messageAdder("Second and most important. If you find yourself outside the city walls be wary of the cave by the river.");
	quinn.messageAdder("Rumor is that that is where the Crimson Bandits leader runs this whole operation. And he isn't known for being understanding.");
	quinn.messageAdder("If you can remember those two things then you should be just fine during your time here.");
	tavern.add_npc(quinn);
	Item flyer("Bounty", "A single bounty is posted on the wall, from a glance the image looks quite familiar.", 0, 500, false);
	tavern.add_item(flyer);
	tavern.add_item(med_mana);	
	this->all_locations.push_back(tavern);
	
	Location alley_north("Horizont Alley", "You are just outside the tavern on a busy city street. To the North you can see the tree tops of the forrest towering over the city walls.");
	NPC bandit1("Guard", "An orc covered in red mail and a vast array of weapons. Not exactly the type of guard you would expect to see compared to what you've seen in games.");
	bandit1.messageAdder("What do you want?");
	bandit1.messageAdder("If you are here to complain about the guard down the streen you can take it up with City Hall.");
	bandit1.messageAdder("Look, he's played too many of those rotten human games. I've asked him to stop with the quotes but he doesn't listen to me.");
	bandit1.messageAdder("That's enough of that. I ask that you please leave me to my work and only bother me if you see that elf running around.");
	alley_north.add_npc(bandit1);
	Item barrel("Barrel", "Wooden barrel sitting off to the side of the pub. Looks pretty beat up, but a couple glints catch your eye from within.", 0, 500, true);
	barrel.add_item(small_mana);
	barrel.add_item(small_mana);
	alley_north.add_item(barrel);
	this->all_locations.push_back(alley_north);
	
	Location alley_south("Vertic Alley", "You are standing in what appears to be a housing district. To the South you can see a tall tower with a giant telescope sticking out the top.");
	NPC bandit2("Guard", "An orc covered in red leather armor. The local citizens seem to be trying to ignore, despite his obvious attempts to draw attention to himself.");
	bandit2.messageAdder("It's-a-YOUU, Citizen!");
	bandit2.messageAdder("If you have some time, would you mind staying for a short amount of time and lending me your ear?");
	bandit2.messageAdder("You know, I used to be a citizen like yourself. But then I got fired from Queen Burger.");
	bandit2.messageAdder("Crazy right? Something about complaints due to my silly phrases while taking orders.");
	bandit2.messageAdder("The numbers Jason, what does a #5 even mean? Or there was..");
	bandit2.messageAdder("What are you having? How are you paying? Oh, and my personal favorite..");
	bandit2.messageAdder("My name is Leeroy, and this is my favorite food in the town! Those were some fun times.");
	bandit2.messageAdder("Thanks for taking the time to listen, most people just walk away after the first one. Please take these as a gift.");
	bandit2.messageAdder("Have a good day citizen and always remember, the truth lies within the cake.");
	alley_south.add_npc(bandit2);
	this->all_locations.push_back(alley_south);
	
	Location basement("Basement", "With the only source of light coming from the door leading outside, \
			you find it difficult to manuever around. Even in the faint light though you can \
			see the thick layers of dust coating every service and random things stacked floor to cieling everywhere.");
	Item book_of_mana("Book of mana", "In a stack of books accross the room. You see one sticking out in \
			the middle, it's gold lettering almost shining. Upon closer look you see that it is the only one with no dust covering it.", 0, 500, false);
	basement.add_item(book_of_mana);
	basement.add_item(white_crystal);
	basement.add_item(med_mana);
	this->all_locations.push_back(basement);
	
	this->all_locations[5].add_location("East", this->all_locations[6]);
	this->all_locations[6].add_location("West", this->all_locations[5]);
	this->all_locations[6].add_location("South", this->all_locations[7]);
	this->all_locations[7].add_location("North", this->all_locations[6]);
	this->all_locations[7].add_location("West", this->all_locations[8]);
	this->all_locations[8].add_location("East", this->all_locations[7]);
	for(auto location : this->all_locations){
                std::cout << sizeof(location) << std::endl;
        }
	
	// Magical Tower(Observatory(Blue Crystal), Library, Alchemy Room, Hall)
 	Location observatory("Observatory", " Stuff here");
	NPC blue_wizard("Blue_wizard", "desc.");
	observatory.add_npc(blue_wizard);
	observatory.add_item(med_mana);
	observatory.add_item(white_crystal);
	this->all_locations.push_back(observatory);

	Location library("Library", "desc");
	Item diamond_chest("Chest", "desc", 0, 500, false);
	diamond_chest.add_item(blue_crystal);
	diamond_chest.add_item(red_crystal);
	diamond_chest.add_item(green_crystal);
	Item book_of_crystals("Book of Crystals", "desc", 0, 500, false);
	library.add_item(diamond_chest);
	library.add_item(book_of_crystals);
	this->all_locations.push_back(library);

	Location alchemy_room("Alchemy Room", "desc");
	NPC green_wizard("Green_wizzard", "desc");
	alchemy_room.add_npc(green_wizard);
	Item grenade("Grenade", "desc.", 0, 10, true);
	Item gold_chest("Chest", "desc.", 0, 500, false);
	gold_chest.add_item(lrg_mana);
	alchemy_room.add_item(grenade);
	alchemy_room.add_item(gold_chest);
	this->all_locations.push_back(alchemy_room);

	Location great_hall("Great Hall", "desc.");
	NPC purple_wizard("Purple_wizard", "desc");
	great_hall.add_npc(purple_wizard);
	Item gold_key("Gold key", "desc.", 0, 2, false);
	great_hall.add_item(gold_key);
	great_hall.add_item(small_mana);
	great_hall.add_item(small_mana);
	this->all_locations.push_back(great_hall);

	this->all_locations[9].add_location("East", this->all_locations[10]);
        this->all_locations[9].add_location("South", this->all_locations[12]);
        this->all_locations[10].add_location("West", this->all_locations[9]);
        this->all_locations[10].add_location("South", this->all_locations[11]);
        this->all_locations[11].add_location("West", this->all_locations[12]);
        this->all_locations[11].add_location("North", this->all_locations[10]);
	this->all_locations[12].add_location("East", this->all_locations[11]);
        this->all_locations[12].add_location("North", this->all_locations[9]);
        for(auto location : this->all_locations){
                std::cout << sizeof(location) << std::endl;
        }
	

}

std::map < std::string, std::function<void(std::vector<std::string>)>>& Game::setup_commands(){
	// Function form pulled from ChatGPT
	this->user_commands = {
            {"?", [this](std::vector<std::string> args) { this->show_help(args); }},
            {"help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"show_help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"speak_with", [this](std::vector<std::string> args) { this->meet(args); }},
            {"talk", [this](std::vector<std::string> args) { this->meet(args); }},
            {"speak", [this](std::vector<std::string> args) { this->meet(args); }},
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
	Location* location = &this->all_locations[1];
	//[rand() % this->all_locations.size()];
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
			std::string cave = "Small_cave";
			if(this->current_location[0]->getName() == cave){
				this->cave_actions += 1;
			}
			this->user_commands[command](tokens);
			if(this->cave_actions > 3 && this->bandit_alive == true){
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
void Game::meet(std::vector<std::string> target){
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
	std::cout << "You are carrying the following items:" << std::endl;
	for(int i = 0; i < this->player_items.size(); ++i){
		std::cout << " - " << this->player_items[i] << std::endl;
	}
	std::cout << "Total inventory weight: " << this->player_weight << std::endl;
}

// Prints location ostream with some additional info
void Game::look(std::vector<std::string> target){
	std::cout << *this->current_location[0];
}

//Prints failure message and quits the game
void Game::quit(std::vector<std::string> target){
	if(this->cave_actions > 2 && this->bandit_alive == true && this->current_location[0] == &this->all_locations[4]){
		std::cout << RED << "While exploring this unknown world, looking for mana, " << \
			"you unfortunately came accross the Leader of the bandits, Sirref. " << \
			"Even though he gave you 3 chances to leave the cave, you did not " << \
			"do so in a timely manner and got killed by his crew. Maybe there " << \
			"was a weapon hidden somewhere you could've used." << RESET << std::endl;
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
							this->player_weight += item_list[j].get_items()[k].getWeight();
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
