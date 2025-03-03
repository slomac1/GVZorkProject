/*
 * Chase Sloma 3/2/25
 *
 * Contains all the methods and variables related to the Game Class.
 * This represents the main meat of these files. As you can see in the
 * include it adds in all of the hpp files already done completed.
 * Giving us access to all of those methods and variables.
 *
 */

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

// Decided to add this after hearing MR.W talk about another group having
// done this in the past. Used Google's AI overview in order to see how
// to set this up and how to implement. The next 5 lines were directly taken
// from that.
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"


class Game{
	private:
		// A map containing all of the commands that the player can use. The key represents 
		// the name of the method to be called while the value is the parameter for that method.
		std::map < std::string, std::function<void(std::vector<std::string>)>> user_commands;

		// A vector of Items that represents the players inventory.
		std::vector<Item> player_items;
		
		// An int value for the total weight of the items in the players inventory.
		int player_weight;
		
		// Due to how the overall game map is layed out and the size of it, I had to split it
		// up into three sections. Trying to put them all in one single vector was causing some 
		// memory to get lost due to the size of the vertex. Each vector represents 4 connected
		// locations. You are unable to move between zones, instead must figure out the teleport
		// mechanic. The starting zone is bundled in with the outer_locations.
		std::vector<Location> town_locations;
		std::vector<Location> tower_locations;
		std::vector<Location> outer_locations;
		
		// A pointer to the current location the player is in. The pointer points to one of the
		// locatoins in the three vectors above this.
		Location* current_location;
		
		// An int value that holds how much mana the elf has consumed.
		int elf_mana;
		
		// A bool that lets the main core game loop know whether the game is still running or
		// not. true if game is still going.
		bool game_running;
		
		// A bool value for a special NPC. This NPC's death triggers the ability to perform
		// other actions in his location.
		bool bandit_alive;
		
		// An in value that goes hand-in-hand with the bandit_alive variable. If too much
		// time is spent where the bandit leader is then the player loses with a special
		// game over message.
		int cave_actions;

	public:
		/*
		 * Initializes a game instance. Does not take any parameters, but sets all of the class
		 * variables. user_commands is set to the method call setup_commands. player_items and 
		 * the 3 vectors of locations are all created, but not set to any value. player_weight,
		 * elf_mana and cave_actions are all set to 0. game_running and bandit_alive set to true.
		 * current_locations is set to the return of the random_location method. Finally
		 * create_world is calles in order to set all of the locations, npcs, and items. 
		 */
		Game();
		
		/*
		 * This method sets up all locations, items and npcs. Does not have any parameters 
		 * and does not return anything. But fills up the location and player items vectors
		 * with the appropiate values and info.
		 */
		void create_world();
		
		/*
		 * This method does not take any parameters. And returns the map containing the 
		 * commands the player can take as keys and the value as the method to be called 
		 * from inputing that command. Only gets called once when initializing the class
		 * by user_commands.
		 * This part of the assignment ended up being the most difficult. Ended up using
		 * ChatGPT after 3 nights in order to figure out how to make this work. It provided
		 * me the structure with 3 examples of the more typical actions that you would see in games.
		 * I then modified it to fit my method calls and added the rest of the calls I needed.
		 */
		std::map < std::string, std::function<void(std::vector<std::string>)>>& setup_commands();
		
		/*
		 * Returns a random location in the form of a Location pointer from all the options minus 2. 
		 * The starting location cannot be set as the random location, as well as the cave location 
		 * where the bandit leader is located. Helps prevent the player from either getting stuck 
		 * or losing early on.
		 */
		Location* random_location();
		
		/*
		 * This method contains the main loop for the game. First outputs the initial message and
		 * sets up the premise for what you are trying to achieve. After that, while game_running
		 * is true it asked for input. Then takes that input and separates the first word as the 
		 * action to be taken, and the rest of the input as the target for that method call. 
		 * This continues till game_running turns to false either through win, lose or quitting.
		 */
		void play();
		
		/*
		 * Although this method does call for a parameter, none is needed. But one must be passed
		 * since our user_commands call for a string to be passed in through user input. This method
		 * shows the player all of the potential actions that they can make, as well as the current 
		 * date and time. There are multiple ways to call most actions, and each is printed. 
		 * The first action is taken out of the list and not shown. Since it is a mystery action 
		 * the player can discover while playing.
		 */
		void show_help(std::vector<std::string> target);
		
		/*
		 * This method allows the player to be able to speak with an NPC in the current location.
		 * If the parameter target does not have the name of one of the NPC's available, then a
		 * message will be printed letting the player know that NPC is not there. Also added 
		 * in a condition for if talking to two specific NPC's. If talk to them enough the player
		 * is rewarded. 
		 */
		void meet(std::vector<std::string> target);
		
		/*
		 * In this method the player attempts to pick-up one of the items in the current location.
		 * If the target parameter does not contain a item name at that location the player
		 * is alerted. Also, if Item is over 100 lbs the player will not be able to pick it up.
		 * If criteria is met, Item is removed from location and added to player inventory.
		 */
		void take(std::vector<std::string> target);
		
		/*
		 * This method allows the player to remove one of there items fron inventory and 
		 * add it to the current locations item vector. If the target parameter does not 
		 * contain a item name in the players inventory then the player is alerted. 
		 * If the current location is currently in the starting one. Then the item is 
		 * destroyed and the mana value of that item is added to elf mana. If elf_mana is at
		 * least 500, then the game is over and the game_won method is called.
		 */
		void give(std::vector<std::string> target);
		
		/*
		 * This method allows the player to be able to move to neighboring locations from
		 * current location. As long as the player is carrying less than 30lbs, and the 
		 * target contains at least one viable direction to move. Then the current location
		 * is set to that directions location. 
		 */
		void go(std::vector<std::string> target);
		
		/*
		 * In this method the player can view all of items they are currently holding.
		 * This method does not require a parameter, but due to how user_commands had
		 * to be set up it has one. This also shows the player there total inventory weight.
		 */
		void show_items(std::vector<std::string> target);
		
		/*
		 * This method calls the ostream operator for the current location which can be seen
		 * in location.hpp. This method also does not require a parameter for same reason as
		 * above.
		 */
		void look(std::vector<std::string> target);
		
		/*
		 * This method also requires no target. If called by player allows them to leave the 
		 * game early and prints out failure message. Also a second lose condition added
		 * to this if the player is killed in there adventure. At the end sets the variable
		 * game_running to false, stopping the loop from continuing in the play method.
		 */
		void quit(std::vector<std::string> target);
		
		/*
		 * First added method, but due to its simplicity I wouldn't count it. Just cleans up
		 * the give method by putting a call in it to this method if the win condition is met.
		 * All this does is print out the 'you win' message and set game_running to false.
		 */
		void game_won();
		
		/*
		 * First actual added method. The player attempts to open a Chest. If there is no Chest
		 * in current location then an error message prints. There is also some chest that are
		 * locked and require a key to open. Which if the player does not have they recieve 
		 * a message letting them know. 
		 */
		void open_chest(std::vector<std::string> target);
		
		/*
		 * Second added method. This is the method that goes with the breakable variable added
		 * to item. If the item is breakable and the parameter target matches with an item
		 * in the player inventory. Then the player destroys that item and the respective 
		 * changes are made.
		 */
		void break_item(std::vector<std::string> target);	
		
		/*
		 * Third added method. There are multiple items throughout the adventure that can be
		 * read. These items are not meant to be carried. The player must be in the location
		 * that holds that item in order to call this method. No parameter is required for
		 * this method. Just the command.
		 */
		void read(std::vector<std::string> target);
		
		/*
		 * Fourth and final added method. The command and target for this method combines
		 * together in order to call this. Both must be written fully and correctly in 
		 * order for the method to be properly called. 
		 */
		void teleport(std::vector<std::string> target);
};
#endif
