/*
 * Chase Sloma 3/2/25
 * C file for item.hpp. Contains all the guts for the methods described in item.hpp
 */

#include "item.hpp"

Item::Item(std::string name, std::string description, int mana, float weight, bool breakable){
	this->setName(name);
	this->setDescription(description);
	this->setMana(mana);
	this->setWeight(weight);
	this->item_contents;
	this->breakable = breakable;
}


std::string Item::getName(){
	return this->name;
}


void Item::setName(std::string name){
	// Checks if the parameter is not blank. Throws an exception if it is.
	try{
		if(name.length() == 0){
			throw ("Item name cannot be blank.");
		}
	}
	// Catches the exception if thrown from try and prints message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	//If no exception thrown, sets the items name.
	this->name = name;
}


std::string Item::getDescription(){
	return this->description;
}


void Item::setDescription(std::string description){
	// Checks if the parameter is not blank. Throws and exception if it is.
	try{
		if(description.length() == 0){
			throw ("Item description cannot be blank.");
		}
	}
	// Catches the exception if one thrown in try and prints message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	// If no exception thrown, sets the items description
	this->description = description;
}


int Item::getMana(){
	return this->mana;
}


void Item::setMana(int mana){
	// Checks if the parameter is an int, though other numeric values minus strings
	// still pass since C++ auto converts. Also checks if int is between 0 and 1000.
	// Throws an exception if either condition is not met.
	try{
		if(typeid(mana) != typeid(int)){
			throw ("Mana must be a integer.");
		}
		if(mana < 0 || mana > 1000){
			throw ("Mana must be at least 0, but no more than 1000.");
		}
	}
	// Catches the exception if one was thrown and prints an error message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	// If no exception was thrown, sets the items mana.
	this->mana = mana;
}


float Item::getWeight(){
	return this->weight;
}


void Item::setWeight(float weight){
	// Checks if the parameter is a float, though other numeric values minus strings
        // still pass since C++ auto converts. Also checks if float is between 0 and 500.
        // Throws an exception if either condition is not met.
	try{
		if(typeid(weight) != typeid(float)){
			throw ("Weight must be a float.");
		}
		if(weight < 0 || weight > 500){
			throw ("Weight must be at least 0, but no more than 500.");
		}
	}
	// Catches the exception if one was thrown and prints an error message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	//// If no exception was thrown, sets the items weight.
	this->weight = weight;
}


std::vector<Item> Item::get_items(){
	return this->item_contents;
}


void Item::add_item(Item item){
	this->item_contents.push_back(item);
}


bool Item::get_breakable(){
	return this->breakable;
}


void Item::remove_item(int index){
	this->item_contents.erase(this->item_contents.begin() + index);
}

