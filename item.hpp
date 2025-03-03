/*
 * Chase Sloma 3/2/25
 *
 * Contains all the methods and variables related to the Item Class.
 * Will be used by the game file in order to pull and set Item info
 * for either a location or the players inventory.
 *
 */


#ifndef CLASS_ITEM
#define CLASS_ITEM

#include <string>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <functional>

class Item{
	
	private:
		std::string name; // Name of the item
		std::string description; // Description of the item
		int mana; // Replaced calories with mana. The mana value of an item 
		float weight; // How heavy is the item 
		std::vector<Item> item_contents; // A vector to hold any items that 
						 // the item carries if able to
		bool breakable; // If the item is breakable or not.
				// True if breakable, false if not.

	public:
		/*
		 * Class initializer. name, description, mana and weight are set to 
		 * its respective setter method in order to check if they are set to
		 * appropiate values. breakable is set to init value. Item_contents
		 * is set with an empty list.
		 */
		Item(std::string name, std::string description, int mana, float weight, bool breakable);
		
		/* 
		 * ostream setter for an Item. Returns os in the following form,
		 * Item.name (Item.mana) - Item.weightlb - Item.description
		 */
		friend std::ostream& operator<<(std::ostream& os, const Item& obj){
			os << obj.name << " (" << obj.mana << " mana) - " \
        		<< obj.weight << "lb - " << obj.description << std::endl;
        		return os;
		}
		
		/*
		 * Getter for items name. Takes no parameters and returns the name
		 * of the item as a string.
		 */
		std::string getName();
		
		/*
		 * Setter for item name.Takes in a string and does not return anything.
		 * If name is blank throws an exception. Else, sets the items name
		 * to the string value.
		 */ 
		void setName(std::string name);
		
		/*
		 * Getter for the item's description. Takes no parameters, and returns
		 * the items description as a string.
		 */
		std::string getDescription();
		
		/*
		 * Setter for item's description. Takes in a string and does not return
		 * anything. If description is blank, throws an exception. Else, sets
		 * item description to the string value.
		 */
		void setDescription(std::string description);
		
		/*
		 * Getter for items mana value. Takes no arguments and returns items
		 * mana as an int.
		 */
		int getMana();
		
		/*
		 * Setter for items mana. Takes an int as a parameter and does not return
		 * anything. If mana is not an int or between the values of 0 and 1000, 
		 * throws an exception. Else, sets items mana to the int value.
		 */
		void setMana(int mana);
		
		/*
		 * Getter for items weight. Takes no argument and returns the float value
		 * of items weight.
		 */
		float getWeight();
		
		/*
		 * Setter for this items weight. Takes in a float value as a paramater
		 * and does not return anything. If the value is not a float or between
		 * the values of 0 and 500. Else, sets item weight equal to the float
		 * value.
		 */
		void setWeight(float weight);
		
		/*
		 * Getter for this Items contents of items. Takes no parameters and
		 * returns the vector of items that this item is carrying.
		 */
		std::vector<Item> get_items();
		
		/*
		 * Takes in another Item as a parameter. And does not return anything.
		 * Adds the parameter item into this items vector containing all the 
		 * items that it holds.
		 */
		void add_item(Item item);
		
		/*
		 * Getter for the this items breakable variable. Takes no parameters
		 * and returns a boolean value. If this returns true, then this item
		 * is breakable.
		 */
		bool get_breakable();
		
		/*
		 * Takes a index value in the form of an int as a parameter and 
		 * returns nothing. Removes the item located at the specified 
		 * index within item_contents. Used with open_chest and
		 * break_item within game to empty an items contents.
		 */
		void remove_item(int index);
};

#endif

