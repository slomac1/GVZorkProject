/*
 * Chase Sloma 3/2/25
 * C file for npc.hpp. Contains all the guts for the methods described in npc.hpp
 */

#include "npc.hpp"

NPC::NPC(std::string name, std::string description){
	this->setName(name);
	this->setDescription(description);
	this->message_num = 0;
	this->messages = {};
}


std::string NPC::getName(){
	return this->name;
}


void NPC::setName(std::string name){
	// Checks if the parameter is not blank. Throws an exception if it is.
	try{
	       if(name.length() == 0){
			throw ("NPC name cannot be blank.");
		}
	}
	// Catches the exception if thrown from try and prints message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	//If no exception thrown, sets the NPC's name.
	this->name = name;
}


std::string NPC::getDescription(){
	return this->description;
}


void NPC::setDescription(std::string description){
	// Checks if the parameter is not blank. Throws and exception if it is.
	try{
		if(description.length() == 0){
			throw ("NPC description cannot be blank.");
		}
	}
	// Catches the exception if one thrown in try and prints message.
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	// If no exception thrown, sets the NPC's description
	this->description = description;
}


void NPC::messageAdder(std::string message){
	this->messages.push_back(message);
}


std::string NPC::messageGetter(){
	// If currently on the last message in the vector. Returns the message
	// without increasing message_num.
	if(message_num == (this->messages.size() - 1)){
		return this->messages[this->message_num];
	}
	// If not on last message in messages vector. Returns the message at 
	// the message_num index and then increments message_num.
	this->message_num++;
	return this->messages[this->message_num - 1];
}


int NPC::get_message_num(){
	return this->message_num;
}


