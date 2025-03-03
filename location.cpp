/*
 * Chase Sloma 3/2/25
 * C file for location.hpp. Contains all the guts for the methods described in location.hpp
 */

#include "location.hpp"

Location::Location(std::string name, std::string description){
	this->setName(name);
	this->setDescription(description);
	this->visited = false;
	this->location_items;
	this->location_npc;
	this->location_neighbors;
}

std::string Location::getName(){
	return this->name;
}

void Location::setName(std::string name){
	// Checks if the parameter is not blank. Throws an exception if it is.
	try{
		if(name.length() == 0){
			throw ("Location name cannot be blank.");
		}
	}
	// Catches the exception if thrown from try and prints message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	//If no exception thrown, sets the Locations name.
	this->name = name;
}

std::string Location::getDescription(){
	return this->description;
}

void Location::setDescription(std::string description){
	// Checks if the parameter is not blank. Throws and exception if it is.
	try{
		if(description.length() == 0){
			throw ("Location description cannot be blank.");
		}
	}
	// Catches the exception if one thrown in try and prints message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	// If no exception thrown, sets the Location's description
	this->description = description;
}

std::map<std::string, std::reference_wrapper<Location>> Location::get_locations(){
	return this->location_neighbors;
}

void Location::add_location(std::string direction,Location& location){
	// Checks if the string direction is either bland or already
	// exist within the map. Throws exception if either are true.
	try{
		if(direction.length() == 0){
			throw ("Neighbor direction cannot be blank.");
		}
		if(this->location_neighbors.count(direction) > 0){
			throw ("Already a neighbor in that direction.");
		}
	}
	// Catches the exception thrown, and then prints message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	// If no exception was thrown, sets the neighbors direction
	// and Location.
	this->location_neighbors.emplace(direction, std::ref(location));
}

void Location::add_npc(NPC npc){
	this->location_npc.push_back(npc);
}

std::vector<NPC>& Location::get_npc(){
	return this->location_npc;
}

void Location::remove_npc(int index){
        this->location_npc.erase(this->location_npc.begin() + index);
}

void Location::add_item(Item item){
	this->location_items.push_back(item);
}

std::vector<Item>& Location::get_items(){
	return this->location_items;
}

void Location::remove_item(int index){
	this->location_items.erase(this->location_items.begin() + index);
}

void Location::set_visited(){
	this->visited = true;
}

bool Location::get_visited(){
	return this->visited;
}

