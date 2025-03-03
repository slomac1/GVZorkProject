/*
 * Chase Sloma 3/2/25
 * C file for game.hpp. Contains all the guts for the methods described in game.hpp
 */

#include "game.hpp"

// Constructor. no parameters.
Game::Game(){
	this->user_commands = setup_commands();
	create_world();
	this->player_items;
	this->player_weight = 0;
	this->town_locations;
	this->tower_locations;
	this->outer_locations;
	this->current_location = random_location();
	this->elf_mana = 0;
	this->game_running = true;
	this->bandit_alive = true;
	this->cave_actions = 0;
}

//Calls and creates all the items, npcs and locations. 
//Sets them to the locations and ties locations together.
void Game::create_world(){
	//These will be repeated items found in multiple locations.
	//Setting up first to keep them all together
	Item small_mana ("Small_mana_potion", "A small bottle filled with "
			"swirling blue liquid.", 50, 1.0, false);
	Item med_mana ("Medium_mana_potion", "A bottle filled with "
			"swirling blue liquid.", 100, 1.0, false);
	Item lrg_mana ("Large_mana_potion", "A large bottle filled with "
			"swirling blue liquid.", 250, 1.0, false);
	Item black_crystal("Black_crystal", "A jagged black crystal, it "
			"is emananating a magical glow.", 0, 1.0, true);
	Item green_crystal("Green_crystal", "A jagged green crystal, it "
			"is emananating a magical glow.", 0, 1.0, true);
	Item blue_crystal("Blue_crystal", "A jagged blue crystal, it is "
			"emananating a magical glow.", 0, 1.0, true);
	Item red_crystal("Red_crystal", "A jagged red crystal, it is "
			"emananating a magical glow.", 0, 1.0, true);
	
	/*
	 * This first grouping(up until the next star comments) 
	 * is the set up for the outer_locations.
	 */

	// Starting location(Black cystal teleport location)
	// the woods where the elf is located: 1 npc, 0 item
	Location start("Grand Ravines Park", "Woods behind GV campus.");
	NPC elf("Ebony", "A elf wizard that recruited you involuntarily "
			"on this crazy journey");
	elf.messageAdder("I still need more mana before I can stop the bandits.");
	elf.messageAdder("Unfortunately I only had the ability to "
			"teleport you once. Though if you have an item with "
			"no mana value I may be able to teleport you using that.");
	elf.messageAdder("I know that doesn't make the most amount of sense, "
			"but if you want to know more there is a book about it.");
	start.add_npc(elf);	
	this->outer_locations.push_back(start);

	// Woods(Green crystal teleport location): 0 npc, 1 item
	Location woods("Woods", "Dark place, tall thick trees that block out the sun.");
	woods.add_item(small_mana);
	this->outer_locations.push_back(woods);
	
	// River: 0 npc, 1(1) item
	Location river("River bank", "The West bank of a river that "
			"seemingly cuts the thick forrest in half. "
			"It goes as far as the eye can see.");
	Item jug("Water_jug", "A small jug, meant to carry water. "
			"Seems to be intact.", 0, 3.0, true);
	Item iron_key("Iron_key", "An old iron key, someone must've "
			"been trying to hide it.", 0, .5, false);
	jug.add_item(iron_key);
	river.add_item(jug);
	this->outer_locations.push_back(river);
	
	// Cabin: 0 NPC, 1(3) item
	Location cabin("Abandoned cabin", "What was once a nice coozy home "
			"is now tattered. Filled with rotten wood and rodents.");
	Item old_chest("Chest", "A chest that has been sitting around as "
			"long as the house has, the fact it still requires "
			"a key is remarkable.", 0, 500.0, false);
	old_chest.add_item(green_crystal);
	old_chest.add_item(blue_crystal);
	old_chest.add_item(red_crystal);
	cabin.add_item(old_chest);
	this->outer_locations.push_back(cabin);
	
	// Cave(Bandit leader location): 2 NPC, 1(2) item, 1 read item
	Location cave("Small cave", "What appeared to be a small cave from "
			"the outside opened up into a baseball diamond size "
			"cavern. In the center of the rooom, a large group "
			"of orcs are gathered around. Standing close behind "
			"them is a much slender figure in a red cloak");
	// Purposefully left with little info and dialogue. Gets updated in 
	// break_item if conditions met.
	NPC red_wizard("???", "A slender individual covered in a red cloak. "
			"There hood pulled up over there head and covering "
			"most of there face.");
        red_wizard.messageAdder("Please leave me be, if he sees you talking "
			"to me he will kill us both.");
        cave.add_npc(red_wizard);
	NPC bandit_leader("Sirref", "A very large orc, covered in armor and "
			"stolen goods from head to toe.");
	bandit_leader.messageAdder("How did you find us?");
	bandit_leader.messageAdder("This will be your only warning, leave now");
	bandit_leader.messageAdder("Wow, you didn't leave. Either your "
			"brave or stupid. This time though, if you do not "
			"leave you will die");
	bandit_leader.messageAdder("Suit yourself, get em' boys");
	cave.add_npc(bandit_leader);
	Item iron_chest("Chest", "A very large chest, probably holding the "
			"bandit's spoils from their latest pillaging.", 0, 500.0, false);
	Item teleportation_book("Book_of_Teleportation", "A blue book, with "
			"what appears to be diamond accents. What would the "
			"bandits want with this?", 0, 500.0, false);
	iron_chest.add_item(lrg_mana);
	iron_chest.add_item(teleportation_book);
	cave.add_item(iron_chest);
	this->outer_locations.push_back(cave);
	
	// Now that all the items for outer_location is set, sets all of the
	// neighbor maps for each one.
	this->outer_locations[1].add_location("East", this->outer_locations[2]);
	this->outer_locations[2].add_location("West", this->outer_locations[1]);
	this->outer_locations[2].add_location("South", this->outer_locations[3]);
	this->outer_locations[2].add_location("North", this->outer_locations[4]);
	this->outer_locations[3].add_location("North", this->outer_locations[2]);
	this->outer_locations[4].add_location("South", this->outer_locations[2]);
	
	/*
         * This second grouping(up until the next star comments)
         * is the set up for the town_locations.
         */

	// Tavern: 1 npc, 1 item, 1 read item
	Location tavern("Quinn's Tavern", "Like something pulled out of a "
			"fantasy book. A tavern filled with creatures of all "
			"sorts, many of which in the same red as the "
			"bandits from earlier.");
	NPC quinn("Quinn", "The tavern keeper. Currently chatting away with "
			"patrons and serving beverages at the bar.");
	quinn.messageAdder("Good evenings traveler, is there anything "
			"I can get for you?");
	quinn.messageAdder("Ah, so you're not from around these parts. "
			"A couple pieces of advice for you.");
	quinn.messageAdder("First, this town isn't exactly the safest of "
			"places. It is currently being ran by the Cardinal Bandits.");
	quinn.messageAdder("Yes, I know. Not the most creative of folks "
			"they are. But be careful trusting anyone that "
			"is wearing red, even the guards.");
	quinn.messageAdder("Second and most important. If you find yourself "
			"outside the city walls be wary of the cave by the river.");
	quinn.messageAdder("Rumor is that that is where the Crimson Bandits "
			"leader runs this whole operation. And he isn't "
			"known for being understanding.");
	quinn.messageAdder("If you can remember those two things then you "
			"should be just fine during your time here.");
	tavern.add_npc(quinn);
	Item flyer("Bounty", "A single bounty is posted on the wall, from "
			"a glance the image looks quite familiar.", 0, 500.0, false);
	tavern.add_item(flyer);
	tavern.add_item(med_mana);	
	this->town_locations.push_back(tavern);
	
	// Alley_north: 1 npc, 1(2) items.
	Location alley_north("Horizont Alley", "You are just outside the "
			"tavern on a busy city street. To the North you can "
			"see the tree tops of the forrest towering over the "
			"city walls.");
	NPC bandit1("Guard", "An orc covered in red mail and a vast array "
			"of weapons. Not exactly the type of guard you would "
			"expect to see compared to what you've seen in games.");
	bandit1.messageAdder("What do you want?");
	bandit1.messageAdder("If you are here to complain about the guard down "
			"the streen you can take it up with City Hall.");
	bandit1.messageAdder("Look, he's played too many of those rotten human "
			"games. I've asked him to stop with the quotes but "
			"he doesn't listen to me.");
	bandit1.messageAdder("That's enough of that. I ask that you please "
			"leave me to my work and only bother me if you see "
			"that elf running around.");
	alley_north.add_npc(bandit1);
	Item street_chest("Chest", "Wooden chest sitting off to the side of "
			"the pub. Looks pretty beat up, but a couple glints "
			"catch your eye from within.", 0, 500.0, false);
	street_chest.add_item(small_mana);
	street_chest.add_item(small_mana);
	alley_north.add_item(street_chest);
	this->town_locations.push_back(alley_north);
	
	// Alley_south: 1 npc, 3 item(talking gift).
	Location alley_south("Vertic Alley", "You are standing in what "
			"appears to be a housing district. To the South "
			"you can see a tall tower with a giant telescope "
			"sticking out the top.");
	NPC bandit2("Guard", "An orc covered in red leather armor. The local "
			"citizens seem to be trying to ignore him, despite his "
			"obvious attempts to draw attention to himself.");
	bandit2.messageAdder("It's-a-YOUU, Citizen!");
	bandit2.messageAdder("If you have some time, would you mind staying "
			"for a short amount of time and lending me your ear?");
	bandit2.messageAdder("You know, I used to be a citizen like yourself. "
			"But then I got fired from Queen Burger.");
	bandit2.messageAdder("Crazy right? Something about complaints due "
			"to my silly phrases while taking orders. Would you "
			"like to hear some of them?");
	bandit2.messageAdder("Great! Let's see, there's.. The numbers sir, "
			"what does a #5 even mean? Or there was..");
	bandit2.messageAdder("What are you having? How are you paying? "
			"Oh, and my personal favorite..");
	bandit2.messageAdder("My name is Jenkins, and this is my favorite "
			"food in the town! Those were some fun times.");
	bandit2.messageAdder("Thanks for taking the time to listen, most "
			"people just walk away after the first one. Please "
			"take these as a gift.");
	bandit2.messageAdder("Have a good day citizen and always remember, "
			"the truth lies within the cake.");
	alley_south.add_npc(bandit2);
	this->town_locations.push_back(alley_south);
	
	// Basement(Red crystal teleport location): 0 npc, 2 item, 1 read item
	Location basement("Basement", "With the only source of light coming "
			"from the door leading outside, you find it "
			"difficult to manuever around. Even in the faint "
			"light though you can see the thick layers of dust "
			"coating every service and random things stacked "
			"floor to cieling everywhere.");
	Item book_of_mana("Book of mana", "In a stack of books accross the room. "
			"You see one sticking out in the middle, it's gold "
			"lettering almost shining. Upon closer look you see "
			"that it is the only one with no dust "
			"covering it.", 0, 500.0, false);
	basement.add_item(book_of_mana);
	basement.add_item(black_crystal);
	basement.add_item(med_mana);
	this->town_locations.push_back(basement);
	
	// Now that all the town locations are set. Setting up all there
	// neighbors.
	this->town_locations[0].add_location("East", this->town_locations[1]);
	this->town_locations[1].add_location("West", this->town_locations[0]);
	this->town_locations[1].add_location("South", this->town_locations[2]);
	this->town_locations[2].add_location("North", this->town_locations[1]);
	this->town_locations[2].add_location("West", this->town_locations[3]);
	this->town_locations[3].add_location("East", this->town_locations[2]);
	
	/*
         * This third and final grouping is the set up for the tower_locations.
         */

	// Observatory(Blue crystal teleport location): 1 npc, 1 item
 	Location observatory("Observatory", "A place to study the stars "
			"and sky. In the center of the room sits a giant "
			"telescope. The walls are covered in charts and maps.");
	NPC blue_wizard("Azul", "An elf, dressed in a long blue cloak. "
			"Occasionally taking a break from viewing out the "
			"telescope to write down some notes.");
	blue_wizard.messageAdder("Sorry, I am a little too busy right now. "
			"If I miss this alignment I will have to wait "
			"another 500 years. The last 500 were rough enough.");
	observatory.add_npc(blue_wizard);
	observatory.add_item(med_mana);
	this->tower_locations.push_back(observatory);
	
	// Library: 0 npc, 1(3) item, 1 read item.
	Location library("Library", "A library so vast it would make the "
			"Library of Congress look like a broom closet. "
			"The ceiling can't even be seen in the glow from "
			"the floating candles.");
	Item diamond_chest("Chest", "A diamond accented chest. On top of "
			"the chest is an image of a crystal.", 0, 500.0, false);
	diamond_chest.add_item(blue_crystal);
	diamond_chest.add_item(red_crystal);
	diamond_chest.add_item(green_crystal);
	Item book_of_crystals("Book of Crystals", "A book, similar in design "
			"to the neighboring chest. Even with a cover made of "
			"diamond, yan see some wear marks due to the amount "
			"it's been handled.", 0, 500, false);
	library.add_item(diamond_chest);
	library.add_item(book_of_crystals);
	this->tower_locations.push_back(library);
	
	// alchemy_room: 1 npc, 2(1) item(grenade location).
	Location alchemy_room("Alchemy Room", "The air in this room is filled "
			"with aromas and vapors. Some familiar, some not. "
			"Large cauldrons line up one of the walls, filled with "
			"a glowing blue liquid.");
	NPC green_wizard("Verdant", "An elf covered in a green cloak. "
			"Scrutinizing over a mixture of herbs, mumbling "
			"quietly to himself.");
	green_wizard.messageAdder("3 gloves of garl... 5 trittleber... 2.. "
			"ugh, where are the..");
	green_wizard.messageAdder("RUBY! where are the humit seeds I asked "
			"you to get yesterday?");
	green_wizard.messageAdder("Oh, you are not Ruby. How did you even get in here?");
	green_wizard.messageAdder("Ahh, that doesn't matter. Have you seen "
			"my asistant anywhere? She is a younger elf, and wears "
			"a red cloak");
	green_wizard.messageAdder("Well if you see her tell her to hurry up with "
			"my ingredients, these potions won't make themselves.");
	alchemy_room.add_npc(green_wizard);
	Item grenade("Red_orb", "A round glass orb, filled with a sparking "
			"red liquid.", 0, 10.0, true);
	Item gold_chest("Chest", "A rather large gold chest sitting next "
			"to the cauldrons.", 0, 500.0, false);
	gold_chest.add_item(lrg_mana);
	alchemy_room.add_item(grenade);
	alchemy_room.add_item(gold_chest);
	this->tower_locations.push_back(alchemy_room);
	
	// great_hall: 1 npc, 3 item.
	Location great_hall("Great Hall", "A massive room, filled with "
			"tables that line every wall. Many people seem to "
			"be preparing the room for a large event.");
	NPC purple_wizard("Lavendar", "A female elf wearing a flowing purple "
			"cloak. Meticulously looking over every detail the "
			"workers are doing.");
	purple_wizard.messageAdder("Helga, have you checked with the Goblin "
			"Commity? I need to know how many are coming.");
	purple_wizard.messageAdder("Yes, what can I do for you?");
	purple_wizard.messageAdder("Where are you? Why this is the Tower of "
			"Sondap, we here are at the forefront of magical study.");
	purple_wizard.messageAdder("If you didn't know that then what are you doi..");
	purple_wizard.messageAdder("Chip, how many times do I have to tell you. "
			"Forks go on the right side.");
	purple_wizard.messageAdder("Please do excuse me, there is much I must attend to.");
	great_hall.add_npc(purple_wizard);
	Item gold_key("Gold_key", "A key made of pure gold, probably not the "
			"best thing to be left laying around.", 0, .5, false);
	great_hall.add_item(gold_key);
	great_hall.add_item(small_mana);
	great_hall.add_item(small_mana);
	this->tower_locations.push_back(great_hall);
	
	// Now that all tower_locations are set up. The neighbor maps for each
	// location are added.
	this->tower_locations[0].add_location("East", this->tower_locations[1]);
        this->tower_locations[0].add_location("South", this->tower_locations[3]);
        this->tower_locations[1].add_location("West", this->tower_locations[0]);
        this->tower_locations[1].add_location("South", this->tower_locations[2]);
        this->tower_locations[2].add_location("West", this->tower_locations[3]);
        this->tower_locations[2].add_location("North", this->tower_locations[1]);
	this->tower_locations[3].add_location("East", this->tower_locations[2]);
        this->tower_locations[3].add_location("North", this->tower_locations[0]);
}


std::map < std::string, std::function<void(std::vector<std::string>)>>& Game::setup_commands(){
	// Function form pulled from ChatGPT, command and method call adjusted after copying
	// in the first 3 lines. 
	this->user_commands = {
            {"Ytisrevinu", [this](std::vector<std::string> args) { this->teleport(args); }},
	    {"?", [this](std::vector<std::string> args) { this->show_help(args); }},
            {"help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"show_help", [this](std::vector<std::string> args) { this->show_help(args); }},
	    {"speak_with", [this](std::vector<std::string> args) { this->meet(args); }},
            {"talk", [this](std::vector<std::string> args) { this->meet(args); }},
            {"speak", [this](std::vector<std::string> args) { this->meet(args); }},
	    {"meet", [this](std::vector<std::string> args) { this->meet(args); }},
	    {"take", [this](std::vector<std::string> args) { this->take(args); }},
	    {"grab", [this](std::vector<std::string> args) { this->take(args); }},
	    {"pickup", [this](std::vector<std::string> args) { this->take(args); }},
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
	// Due to splitting all locations into 3 sub sections. Had to use
	// a random int to decide which location to pull a random location from.
	int x = rand() % 3;
	Location* location;
	if(x == 0){
		location = &this->outer_locations[1 + rand() % 3];
	}
	else if(x == 1){
		location = &this->town_locations[rand() % 4];
	}
	else{
		location = &this->tower_locations[rand() % 4];
	}
	return location;
}


//Main core loop. First describes the game. while game in progress, it continues to loop. 
void Game::play(){
	// Opening message for the player
	std::cout << "In order to find a subject for your next writing paper, "
	"you decided that it would be a good idea to go for a walk through \n"
	"Grand Ravines Park behind school. While on you walk you start to hear "
        "a lot of shouting coming from the distance, when all of a sudden you \n"
	"get tackled to the ground. Before yelling a hand covers your mouth "
        "as the stranger beckons you to stay quiet. He points his finger down \n"
	"the trail were you see a bunch of orcs, clad in red armor and "
	"brandishing weapons of all sorts. Orcs aren't real you tell yourself. \n"
	"But as you look back to the stranger you notice his pointed ears, "
	"and long blond hair. It was an elf. Now you know you have to be \n"
	"dreaming. As the orcs move out of sight he helps you to your feet. "
	"'Sorry about that, they would have attacked you if they saw you.' \n"
	"Still in disbelief you look at him more closely. Yup, not "
	"prosethetics, and the black cloak looks waay to authentic to be for \n"
	"a cosplay. As if he could read your thoughts he started speaking. "
	"'Yes, I am an elf. My name is Ebony, and I am a wizard of Sondap. I \n"
	"know this is all a bit crazy, but I need your help. Those orcs are "
	"here to try and take over " << YELLOW << "Dnarg" << RESET <<", and I \n"
	"am about 500 mana short in order to be able to push them back. I can keep them "
	"occupied, but I need you to find me more mana and bring it back to \n"
	"me so I can push them back. I can send you to my world once, but you will "
	"have to find your own way back.' Before you could ask a question, or \n"
	"even utter a world, you feel and see everything around you turn to "
	"black and start to turn. Like the fabric of space was being turned \n"
	"inside out. When you open your eyes you realize that you are "
	"definitely not in West Michigan anymore. And with that, your \n"
	"adventure begins." << std::endl;

        // The next line is a just to let the player know how to get started if they are not aware
	// by providing the help method action call	
	std::cout << BLUE << "Type 'help' to get a list of actions you can take." << RESET << std::endl;
	
	// Main loop for the entire game. Keeps going as long as game_running remains true.
	while(this->game_running == true){

		// Set up for variables to use while dissecting player input and 
		// calling commands. Set up in loop so they reset after each input
		std::string user_input;
        	std::string command;

		// Setting this to an empty string so that the method call will still
		// work if only the command is typed for certain methods
        	std::vector<std::string> tokens = {""};
		
		// User input call
        	std::cout << std::endl << BLUE << "What is you command: " << RESET;
		
		// Sets the whole input as the string user_input
        	std::getline(std::cin, user_input);
		std::cout << std::endl;
		
		// Setting space character in order to find the split in string
        	char space = ' ';
		
		// Int variable to keep track where in the user_input the last space was
        	int x = 0;

		for(int i = 0; i < user_input.length(); ++i){
			
			// Checks if the current user_input index is a space
			if(user_input.at(i) == space){

				// If index is a space and command is empty.
				// Sets command = to start of user_input string to space
				if(command.length() == 0){
					command = user_input.substr(x, i);
					x = i + 1;
				}

				// Instead of command the segment of string is added
				// into the target vector
				else{
					tokens.push_back(user_input.substr(x, i - x));
					x = i + 1;
				}
			}

			// If no space is found, user_input was a single word.
			// That word is set as the command and target remains an empty string.
			else if(i == (user_input.length() - 1)){
				if(command.length() == 0){
					command = user_input.substr(x, i + 1);
				}
				else{
					tokens.push_back(user_input.substr(x, i - x + 1));
				}
			}
		}

		// Checks if command is in user_inputs
		if(this->user_commands.count(command) > 0){

			// Additional check for if action is being done in a particular location.
			// If it is cave_actions is increased by 1
			std::string cave = "Small cave";
			if(this->current_location->getName() == cave){
				this->cave_actions += 1;
			}
			
			// Runs the command from user input
			this->user_commands[command](tokens);

			// After command is run checks if one of the fail cases is true and
			// ends the game if it is.
			if(this->cave_actions > 3 && this->bandit_alive == true){
                		quit({""});
        		}
		}

		// If command is not in user_inputs, lets the user know there first word in
		// there input was not a viable command.
		else{
			std::cout << "Invalid command" << std::endl;
		}
	}
}


//Prints out a list of the available commands and gives the time
void Game::show_help(std::vector<std::string> target){
	
	std::string teleport = "Ytisrevinu";
	std::time_t result = std::time(nullptr);
	std::cout << "Current date and time: " << std::asctime(std::localtime(&result));
	std::cout << "Try using one of these commands:" << std::endl;
	
	// Loops through all the user_commands and prints there key
	for(const auto& key : this->user_commands){
		if(key.first != teleport){
			std::cout << "  - " << key.first << std::endl;
		}
	}
}


//Checks if target is in the room and talks to them if able
void Game::meet(std::vector<std::string> target){

	// Setting this variable for ease of reading when used multiple times
	// further down this chain. Set as a reference so the actual npc is being
	// pulled instead of a copy
	auto& npc_list = this->current_location->get_npc();

	// First loop iterates over each element in the target vector
	for(int i = 0; i < target.size(); ++i){

		// Next loop iterates over each npc in the location
		for(int j = 0; j < npc_list.size(); ++j){

			// If the target and npc.name match, then the next message
			// for the npc is outputed and there message_num increased by 1
			if(target[i] == npc_list[j].getName()){

				std::cout << npc_list[j].messageGetter() << std::endl;

				// Additional checks for if either one of the Guards or Ruby is being talked
				// to. If at a certain message_num the player is gifted items from that npc
				// and those items are added into inventory.
				std::string guard = "Guard";
				std::string ruby = "Ruby";
				
				// Guard check
				if(npc_list[j].getName() == guard && npc_list[j].get_message_num() == 8){
					Item green_crystal("Green_crystal", "A jagged green crystal, it "
							"is emananating a magical glow.", 0, 1.0, true);
        				Item blue_crystal("Blue_crystal", "A jagged blue crystal, it is "
							"emananating a magical glow.", 0, 1.0, true);
        				Item red_crystal("Red_crystal", "A jagged red crystal, it is "
							"emananating a magical glow.", 0, 1.0, true);
					this->player_items.push_back(green_crystal);
					this->player_items.push_back(blue_crystal);
					this->player_items.push_back(red_crystal);
					this->player_weight += 3.0;
				}
				// Ruby check
				else if(npc_list[j].getName() == ruby && npc_list[j].get_message_num() == 7){
					Item med_mana ("Medium_mana_potion", "A bottle filled with "
							"swirling blue liquid.", 100, 1.0, false);
					this->player_items.push_back(med_mana);
					this->player_weight += 1.0;
				}
				return;
			}
		}
	}
	std::cout << "That NPC does not appear to be in this location." << std::endl;
	return;
}


//If target item is in the room it will take item from room location and put into player inventory
void Game::take(std::vector<std::string> target){
	// Setting this variable for ease of reading when used multiple times
        // further down this chain. Set as a reference so the actual item is being
        // pulled instead of a copy
	auto& item_list = this->current_location->get_items();

	// First loop iterates over each element in the target vector
	for(int i = 0; i < target.size(); ++i){

		// Next loop iterates over each item in the location
		for(int j = 0; j < item_list.size(); ++j){
			
			// If target and item.name match, as well as item is not over 100lbs.
			// The item is added to player inventory and removed from locations
			// item vector.
			if(target[i] == item_list[j].getName()){
				if(item_list[j].getWeight() > 100){
					std::cout << "Item is either too heavy to pick up or "
						"seems to be magically bound to the room." << std::endl;
					return;
				}
				std::cout << "Picked up " << item_list[j].getName() << \
					" and added to inventory." << std::endl;
				this->player_items.push_back(item_list[j]);
				this->player_weight += item_list[j].getWeight();
				this->current_location->remove_item(j);
				return;
			}
		}
	}
	std::cout << "Item does not exist in this location. Try another command." << std::endl;
	return;
}


//Takes the item, if able, from the player inventory and adds it to current location inventory. 
//If in location with elf, checks if 'edible' and adds mana amount. If not edible, transport to random location
void Game::give(std::vector<std::string> target){
	
	// First loop iterates over each element in the target vector
	for(int i = 0; i < target.size(); ++i){

		// Next loop iterates over each item in the location
		for(int j = 0; j < this->player_items.size(); ++j){

			// First checks if one of the targets and item.name matches
			if(target[i] == this->player_items[j].getName()){

				// Checks if in starting location
				if(this->current_location == &this->outer_locations[0]){

					// If in starting location checks if item has 0 mana.
					// If 0 mana then the player is teleported to a random location
					if(this->player_items[j].getMana() == 0){
						this->current_location = random_location();
						std::cout << "As Ebony tries to get mana from the " << \
							this->player_items[j].getName() << ", his body " << \
							"immediately rejects it and you get blasted with " << \
							"another teleportation spell." << std::endl;
					}

					// Checks if win condition is met after adding mana value.
					// If not, the elf lets the player know how much more he needs.
					else{
						this->elf_mana += this->player_items[j].getMana();
						if(this->elf_mana > 499){
							game_won();
						}
						else{
							std::cout << "Thanks for the mana, but I still need " << \
							(500 - this->elf_mana) << " more to defeat the bandits." << std::endl;
							return;
						}
					}
				}

				// If in any other location other than starting. The item is removed
				// from players inventory and added to current locations item vector.
				else{
					std::cout << "Dropped " << this->player_items[j].getName() << \
						" in " << this->current_location->getName() << std::endl;
					this->player_weight -= this->player_items[j].getWeight();
					this->current_location->add_item(this->player_items[j]);
				}
				this->player_items.erase(this->player_items.begin() + j);
				return;
			}
		}
	}
	std::cout << "Unable to drop that item" << std::endl;
	return;
}


//Sets the current location visited status to true and moves to target location 
//if able and player weight not over 30 lbs
void Game::go(std::vector<std::string> target){

	// Sets current location to being visited
	this->current_location->set_visited();

	// Checks if player weight is over 30 and prints error message if it is
	if(this->player_weight > 30){
		std::cout << "You are carrying too much weight and are unable to move." << std::endl;
		return;
	}

	// Loop iterates over each element in the target vector
	for(int i = 0; i < target.size(); ++i){

		// Checks if target string is a key in current locations neighbors map.
		// If it is sets the current location to that keys value.
		if(this->current_location->get_locations().count(target[i])){
			this->current_location = &this->current_location->get_locations().at(target[i]).get();
			std::cout << "Moved to " << this->current_location->getName() << std::endl;
			return;
	 	}		
        }
	std::cout << "Unable to move in that direction" << std::endl;
	return;	
}


//shows all the items in the players inventory and total carry weight
void Game::show_items(std::vector<std::string> target){
	std::cout << "You are carrying the following items:" << std::endl;

	// Iterates over each item in the players inventory and prints its ostream operator
	for(int i = 0; i < this->player_items.size(); ++i){
		std::cout << " - " << this->player_items[i];
	}
	std::cout << "Total inventory weight: " << this->player_weight << std::endl;
}


// Prints current locations ostream. Which includes the name and description
// of current location, if there are any npc's or item's in the location, and
// if and in what direction are any neighbors
void Game::look(std::vector<std::string> target){
	std::cout << *this->current_location;
}


//Prints failure message and quits the game
void Game::quit(std::vector<std::string> target){

	// If the player lingers in the cave too long while the bandit leader is present.
	// The bandits kill the player and the game ends.
	if(this->cave_actions > 2 && this->bandit_alive == true && this->current_location == &this->outer_locations[4]){
		std::cout << RED << "While exploring this unknown world, looking for mana, " << \
			"you unfortunately came accross the Leader of the bandits, Sirref. " << \
			"Even though he gave you 3 chances to leave the cave, you did not " << \
			"do so in a timely manner and got killed by his crew. Maybe there " << \
			"was a weapon hidden somewhere you could've used." << RESET << std::endl;
	}

	// The fail message for just quitting the game.
	else{
		std::cout << RED << "You failed to find enough mana to bring to the Elf. " << \
			"Due to his weakened state he was killed while trying to " << \
			"defend the GV campus from the bandit invasion. The bandits " << \
			"successfully invaded and destroyed the school in the proccess." << RESET << std::endl;
	}	
	this->game_running = false;
}

// Game winning message printer and game ender
void Game::game_won(){
	std::cout << GREEN << "Congratulations! You successfully helped Ebony in " << \
		"fending off the Crimson Bandits from pillaging and destroying the " << \
	       	"school. You agreed to give him back all the items that you have " << \
		"found while exploring his world. As fun as having a keepsake would " << \
		"be, you understood that our world was not ready to coexist with " << \
		"theres and was not something that should be left to chance. So with " << \
		"that it was time to return to class. Though nobody will believe you, " << \
		"at least you found an interesting topic for your next " << \
		"creative paper!" << RESET << std::endl;
	this->game_running = false;
	return;
}


//First additional command. Open chest. If there is a Chest in the current location this 
//allows the player to try and open it and acquire it contents
void Game::open_chest(std::vector<std::string> target){

	// Two of the chest require keys. Setting these variables and loop to check
	// if player is holding them.
	bool gold = false;
	bool iron = false;
	std::string gold_str = "Gold_key";
	std::string iron_str = "Iron_key";

	// Iterates over the the players inventory looking for the iron and gold key.
	// If found there respective bool values are set to true.
	for(int i = 0; i < this->player_items.size(); ++i){
		if(this->player_items[i].getName() == gold_str){
			gold = true;
		}
		else if(this->player_items[i].getName() == iron_str){
			iron = true;
		}
	}
	
	// Setting string variable to check against target
	std::string goal = "Chest";

	// Setting this variable for ease of reading when used multiple times
        // further down this chain. Set as a reference so the actual item is being
        // pulled instead of a copy.
	auto& item_list = this->current_location->get_items();

	// First loop iterates over each element in the target vector
	for(int i = 0; i < target.size(); ++i){

		// Second loop iterates over each element in the current locations
		// item vector.
		for(int j = 0; j < item_list.size(); ++j){

			// First checks if the target is located in the current location.
			if(target[i + 1] == item_list[j].getName()){

				// Next checks to make sure player is trying to open only a chest
				// and not another random item.
				if(target[i + 1] == goal){

					// Checks if the player has already opened this chest
					if(item_list[j].get_items().size() == 0){
						std::cout << "You opened the chest, but it is empty." << std::endl;
						return;
					}
					else{

						// Open condition for chest in cave with bandit leader. Bandit leader must be gone
						// in order for this chest to open.
						if(this->current_location == &this->outer_locations[4] && this->bandit_alive == true){
							std::cout << "There is not a clear path to the " << \
								"chest with the bandits in the room." << std::endl;
							return;
						}

						// For chest in cabin. Need iron key to open.
						else if(this->current_location == &this->outer_locations[3] && iron == false){
							std::cout << "Chest is locked, maybe there is a key somewhere" << std::endl;
							return;
						}

						// For chest in library. Need gold key to open.
						else if(this->current_location == &this->tower_locations[2] && gold == false){
                                                        std::cout << "Chest is locked, maybe there is a key somewhere" << std::endl;
							return;
                                                }

						// If all conditions met the chest is opened and the contents are added
						// to the player inventory and removed from the chest's item vector.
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
				}
				// Error message for if tyring to open something other than chest.
				else{
					std::cout << "You cannot open that" << std::endl;
        				return;
				}
			}
		}
		// Error message if trying to open a chest in a room without a chest.
		std::cout << "There is no chest in this location to open." << std::endl;
		return;
	}
}


// Second additional command. Break item. Checks if an item is breakable and
// performs respective actions if it is.
void Game::break_item(std::vector<std::string> target){

	// Setting string variables for all breakable items. Similar to what
	// was done in open_chest. 
	std::string black = "Black_crystal";
	std::string red = "Red_crystal";
	std::string blue = "Blue_crystal";
	std::string green = "Green_crystal";
	std::string jug = "Water_jug";
	std::string grenade = "Red_orb";

	// First loop iterates over each element in the target vector.
	for(int i = 0; i < target.size(); ++i){

		// Second loop iterates over each element in the players inventory.
		for(int j = 0; j < this->player_items.size(); ++j){

			// Checks if the target string matches an items name in players inventory.
			if(target[i] == this->player_items[j].getName()){

				// Verifies the item is breakable before continuing.
				if(this->player_items[j].get_breakable() == false){
					std::cout << "That item is not breakable" << std::endl;
					return;
				}

				// First 4 else if's check if the item is one of the crystals. If it is 
				// the current location is changed to that crystals teleport location
				// and the item is removed from players inventory.
				else if(target[i] == black){	
					std::cout << "As the crystal breaks you feel the space around" << \
					      " you start to bend, and the next moment you are" << \
					      " somewhere else." << std::endl;
					this->current_location = &this->outer_locations[0];
					this->player_weight -= this->player_items[j].getWeight();
					this->player_items.erase(this->player_items.begin() + j);
					return;
				}
				else if(target[i] == red){
					std::cout << "As the crystal breaks you feel the space around" << \
                                              " you start to bend, and the next moment you are" << \
                                              " somewhere else." << std::endl;
					this->current_location = &this->town_locations[3];
					this->player_weight -= this->player_items[j].getWeight();
					this->player_items.erase(this->player_items.begin() + j);
					return;
				}
				else if(target[i] == blue){
					std::cout << "As the crystal breaks you feel the space around" << \
                                              " you start to bend, and the next moment you are" << \
                                              " somewhere else." << std::endl;
                        		this->current_location = &this->tower_locations[0];
					this->player_weight -= this->player_items[j].getWeight();
					this->player_items.erase(this->player_items.begin() + j);
                			return;
				}
				else if(target[i] == green){
					std::cout << "As the crystal breaks you feel the space around" << \
                                              " you start to bend, and the next moment you are" << \
                                              " somewhere else." << std::endl;
          		        	this->current_location = &this->outer_locations[1];
					this->player_weight -= this->player_items[j].getWeight();
					this->player_items.erase(this->player_items.begin() + j);
                			return;
				}

				// Checks if item being breaked is the water jug. If so the item is destroyed,
				// its contents are added to player inventory and weight is adjusted. 
				else if(target[i] == jug){
					std::cout << "As the jug shatter to pieces an iron" << \
					       " key falls out of it." << std::endl;
                                        this->player_items.push_back(this->player_items[j].get_items()[0]);
					this->player_weight += this->player_items[j].get_items()[0].getWeight();
					this->player_weight -= this->player_items[j].getWeight();
                                        this->player_items.erase(this->player_items.begin() + j);
                                        return;
				}

				// Final check sees if the breakable item is the grenade. Throwing this item causes
				// quite a few changes if thrown in the correct location. 
				else if(target[i] == grenade && this->current_location == &this->outer_locations[4]){
					
					// First lets the player now what happened after throwing the orb
					std::cout << "Despite not knowing it's purpose you threw the red orb at " << \
						"the group of bandits. Upon impact the orb blew up in a fiery " << \
						"blaze and threw you back against the wall. With a ringing in " << \
						"your ear you are woken up by the cloaked individual, her hood " << \
						"now off exposing her elven features. With her help you get back " << \
						"on your feet. Examing the room it appears that no bandit " << \
						"survived the blast, but after another look you notice that " << \
						"Sirref is no where to be seen." << std::endl;  
                                        
					// Both the bandit and ??? are removed from the cave. Ruby is added to 
					// take ??? now that we know who she is and have the ability to fully
					// talk to her now.
					this->bandit_alive = false;
					this->current_location->remove_npc(0);
					this->current_location->remove_npc(0);
					NPC ruby("Ruby", "A young elf wearing a red cloak. Now that the "
							"bandits are gone she looks much more relaxed.");
                                        ruby.messageAdder("Sirref is alive. His armor protected him from the "
							"blast, and then he used a crystal to teleport out.");
					ruby.messageAdder("With all of his men here now gone my family should "
							"be safe. He probably joined up with the rest of his "
							"forces trying to invade Dnarg.");
					ruby.messageAdder("Guy is damn near impossible to kill. Luckily the "
							"only person who can probably try to stop him is already there.");
					ruby.messageAdder("An elf wizard who dresses in black, Ebony...");
					ruby.messageAdder("You know him?");
					ruby.messageAdder("So he sent you here to get him more mana for him while "
							"he fights. I'm impressed, you've done well so far.");
					ruby.messageAdder("Here take this, it ought to help you protect your home.");
					ruby.messageAdder("Good luck, human.");
					this->outer_locations[4].add_npc(ruby);

					// Removes the orb from the players inventory.
					this->player_weight -= this->player_items[j].getWeight();
                                        this->player_items.erase(this->player_items.begin() + j);
                                        return;
                                }
				// If the grenade is thrown and the player is not in the cave. The game ends
				// and a failure message is printed out.
				else if(target[i] == grenade){
					std::cout << RED << "Despite not knowing what it was going to do you " << \
						"decided that throwing the red orb was a good idea in your " << \
					        "current situation. The last thing you remember is seeing the " << \
						this->current_location->getName() << " burst into flames. " << \
						"Unfortunately no one survived the blast and your adventure " << \
						"was cut short. GAME OVER." << RESET << std::endl;
					this->game_running = false;
					return;
				}	
			}	
		}
	}
	std::cout << "You can not break that item" << std::endl;
	return;
}


// Third added method. Holds the contents for the 4 readable items and prints
// them if the player is in the locations with them. Since the items cannot leave
// the room the conditions are set to being in the correct room rather than adding
// another is_readable variable to the Item class.
void Game::read(std::vector<std::string> target){

	// Book of Mana in the basement
	if(this->current_location == &this->town_locations[3]){
		std::cout << "Book of Mana" << std::endl << "Chapter 1: With the " << \
			"discovery of our ability to use magic over the past decade, " << \
			"our only set back has been our inability to use it for long " << \
			"periods of time. It appears that each individual has there " << \
			"own limits on what they are able to do. To better express " << \
			"this, we have come with the term to explain this. Mana. " << \
			"Each person has certain amounts, and once they use it up " << \
			"they must wait some time before they can use it again..." << std::endl;
		std::cout << "Chapter 10: With great effort we have finally found a " << \
			"way to increase the amounts of mana within people, through " << \
			"the use of potions. Over the last century we have finally " << \
			"figured out what mana is and have found a way to create it " << \
			"with herbs and other ingredients to turn it into a potion. " << \
			"Once the potion is consumed, the individuals mana levels " << \
			"increase with the amount they consume. Even allowing those " << \
			"who normally don't have the ability to use magic to be able " << \
			"to cast low level spells. Granted they still must chant " << \
			"the incantation." << std::endl;
		std::cout << "Author: " << YELLOW << "Ytisrevinu" << RESET << std::endl;

	}

	// Wanted poster in the Tavern
	else if(this->current_location == &this->town_locations[0]){
		std::cout << "Wanted" << std::endl \
			<< "Ebony, elf male, last seen wearing a black cloak" << std::endl << \
			"Considered to be armed and extremely dangerous" << std::endl << \
			"Notify the authorities if seen" << std::endl << \
			"Reward: 10,000 gold" << std::endl;

	}

	// Book of Teleportation in the Cave
	else if(this->current_location == &this->outer_locations[4]){
		std::cout << "Book of Teleportation" << std::endl << "The very first " << \
			"spell myself and my brothers first discovered was " << \
			"teleportation. Was almost like something out of a dream. " << \
			"To be able to instantly move from one place to another as " << \
			"if you were just stepping through a door. Though this was " << \
			"before we knew that were limits on our ability to repeatedly " << \
			"use. Yellav ended up getting stuck on an remote island, and " << \
			"Ytisrevinu in Antartica for 2 days trying to one up eachother " << \
			"on exotic locations. This spell should be used with caution " << \
			"though, for one mistake could see you teleporting into a wall " << \
			"or another solid object, poor Yorrick." << std::endl << \
			"Author: " << YELLOW << "Etats" << RESET << std::endl;

	}

	// Book of Crystals in the library
	else if(this->current_location == &this->tower_locations[1]){
		std::cout << "Book of Crystals" << std::endl << "After much testing I " << \
			"have finally discovered a way to inscribe specific spells " << \
			"onto an item. There is one drawback though. The item must be " << \
			"destroyed in order to release and cast the spell. And the " << \
			"spell is only cast on the individual who destroyed it." << \
			std::endl << "Crystals. Crystals are the best item in order to " << \
			"transcribe spells onto. Strong enough to not break accidently, " << \
			"but fragile enough to break whether being thrown or crushed. " << \
			"Though the only spell that seems to regulalry work in all " << \
			"tests is the teleportation spell. There have been a little " << \
			"more than comfortable amount of accidents with any other spells. " << \
			"The issue now though is finding a solid source to be able to " << \
			"keep a solid supply of them. Maybe we can hire the goblins..." << \
			std::endl << "Author: " << YELLOW << "Yellav" << RESET << std::endl;
	}
	
}


// Final added method. Allows the player to cast the one spell in the game. The spell is 
// hidden within the books and initial set up. If the player can figure it out it allows
// them to teleport to the elf. With only one black crystal this is the only other way 
// to return to the elf.
void Game::teleport(std::vector<std::string> target){
	std::string valley = "Yellav";
	std::string state = "Etats";
	std::string grand = "Dnarg";

	// The command and first three words in the target must exactly match
	// in order for this to work.
	if(target[1] == state && target[2] == valley && target[3] == grand){
		this->current_location = &this->outer_locations[0];
		std::cout << "As the last word leaves your mouth you feel" << \
		       " the space around you start to bend, and the next " << \
		       "moment you are back to where it all began." << std::endl;
		return;
	}
	std::cout << "As you speak the last word you can feel something " << \
		"trying to pull on you, but after a bit nothing happens. " << \
		"You can feel your close, but the incantation is still " << \
		"slightly off." << std::endl;
	return;
}

// Starts a new instance of the game class and begins the game.
int main(){
	Game game;
	game.play();
	return 0;
}
