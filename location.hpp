/*
 * Chase Sloma 3/2/25
 *
 * Contains all the methods and variables related to the Location Class.
 * Will be used by the game file in order to pull and set Location info
 * including the NPC and items in that location as well as what other 
 * locations are neighbors to it.
 *
 */

#ifndef CLASS_LOCATION
#define CLASS_LOCATION

#include <functional>
#include <string>
#include <iostream>
#include <vector>
#include <map>
#include "npc.hpp"
#include "item.hpp"

class Location{

	private:
		std::string name; // Name of this Location
		std::string description; // Description of this Location
		bool visited; // Whether or not the player has been to this Locaiton or not.
			      // true if player has, false if they have not.
		std::vector<Item> location_items; // Vector with all of the Items 
						  // that are within this Location
		std::vector<NPC> location_npc; // Vector with all of the NPCs 
					       // that are within this Location
		std::map<std::string, std::reference_wrapper<Location>> location_neighbors;
		// A map containing all of this Locations Location neighbors. The key is the
		// direction that the neighbor is in, and the value is the Location that is
		// in that direction.

	public:
		/*
                 * Class initializer. name, and description are set using there repective
                 * setters with the string as a parameter. Visited is set to false. 
		 * The item and npc vectors, as well as the neighbors map are set with
		 * no predetermined respective key and/or values.
                 */
		Location(std::string name, std::string description);
		
		/*
                 * ostream setter for a Location. Returns the os in the form of
                 * Location.name - Location.description
		 *
		 * Either a list of the NPCs here with there ostream operator or
		 * the message 'you are alone;
		 *
		 * Either a list of the Items with there ostream operator or the
		 * message 'There are no items in this location.'
		 *
		 * Either a list of the locations you can go first labeles with 
		 * the direction. Or if no neighbors than left blank.
                 */
		friend std::ostream& operator<<(std::ostream& os, Location& obj){
                        // Prints locations name and description
                        os << obj.name << " - " << obj.description \
                        << std::endl << std::endl;

                        // If there is any NPC's in the room, prints there names
			// and description
                        if(obj.location_npc.size() > 0){
                                os << "You see the following NPCs:" << std::endl;
                                for(int i = 0; i < obj.location_npc.size(); i++){
                                        os << "  - " << obj.location_npc[i];
                                }
                        }
			else{
				os << "You are alone." << std::endl;
			}
			std::cout << std::endl;

                        // If there are any items in the room, prints there names, 
			// description, mana value and weight.
                        if(obj.location_items.size() > 0){
                                os << "You see the following Items:" << std::endl;
                                for(int i = 0; i < obj.location_items.size(); i++){
                                        os << "  - " << obj.location_items[i];
                                }
                        }
			else{
				os << "There are no items in this location." << std::endl;
			}
			std::cout << std::endl;
			
                        // If there are any neighbors, prints there direction and the name
			// of that location
                        if(obj.location_neighbors.size() > 0){
                                os << "You can go in the following Directions:" << std::endl;
                                for(auto& j : obj.location_neighbors){
                                        os << "  - " << j.first << " - " << \
                                        j.second.get().getName();

                                        if(j.second.get().get_visited() == true){
                                                os << " (Visited)";
                                        }
                                        os << std::endl;
                                }
                        }
			return os;
                }
		
		/*
                 * Getter for locations name. Takes no parameters and returns the name
                 * of the location as a string.
                 */
                std::string getName();
		
		/*
                 * Setter for location name.Takes in a string and does not return anything.
                 * If name is blank throws an exception. Else, sets the locations name
                 * to the string value.
                 */
                void setName(std::string name);
		
		/*
                 * Getter for the location's description. Takes no parameters, and returns
                 * the location's description as a string.
                 */
                std::string getDescription();
		
		/*
                 * Setter for location's description. Takes in a string and does not return
                 * anything. If description is blank, throws an exception. Else, sets
                 * location description to the string value.
                 */
                void setDescription(std::string description);

		/*
		 * Getter for the map that contains this locations neighbors. Does not take
		 * any parameters. 
		 */
		std::map<std::string, std::reference_wrapper<Location>> get_locations();
		
		/*
		 * This method adds a neighbor to this locations map of neighbors. Takes in
		 * a string that represents the direction the location is in and a pointer
		 * to the locations itself. Sets the key to the direction and the value to
		 * a ref_wrap of the location that is in that direction. Throws an exception
		 * if the direction is blank, or if that direction already exist as a key
		 * in the map. 
		 */
		void add_location(std::string direction,Location& location);
		
		/*
		 * Adds a NPC to this location's vector of NPC's. Takes an NPC as a parameter
		 * and does not return anything.
		 */
		void add_npc(NPC npc);
		
		/*
		 * Getter for this locations vector of NPC's. Does not take any parameters.
		 * Returns a reference to the vector instead of the vector itself. Want to make
		 * sure when making changes to an NPC's messages that it updates the actual NPC
		 * and not a copy of it.
		 */
		std::vector<NPC>& get_npc();
		
		/*
		 * Added this method, not in original instructions. Takes an index value as a 
		 * parameter and does not return anything. Takes the index number and removes the
		 * NPC that is at that index in the vector of NPC's. Allows for the removing of 
		 * NPC's from locations when certain events happen while playing.
		 */
		void remove_npc(int index);
		
		/*
                 * Adds a Item to this location's vector of Item's. Takes an Item as a parameter
		 * and does not return anything.
                 */
		void add_item(Item item);
		
		/*
                 * Getter for this locations vector of Item's. Does not take any parameters.
                 * Returns a reference to the vector instead of the vector itself. Want to make
		 * sure we are accessing the item itself instead of a copy of it in case any changes
		 * need to be made to it.
                 */
		std::vector<Item>& get_items();
		
		/*
		 * Added in this method. Allows for a cleaner way in order to remove an item from 
		 * a location when picking up the item into players inventory. Takes an index value
		 * as a parameter and does not return anything.
		 */
		void remove_item(int index);
		
		/*
		 * Setter method for changing whether or not this location was visited. Sets the 
		 * initial false value to true. No parameters and does not return anything.
		 */
		void set_visited();
		
		/*
		 * Getter method for this locations visited variable. Does not take any parameter,
		 * but returns the boolean value of visited.
		 */
		bool get_visited();

};
#endif
