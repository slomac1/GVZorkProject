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
	try{
	       if(name.length() == 0){
			throw ("NPC name cannot be blank.");
		}
	}
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}

	this->name = name;
}

std::string NPC::getDescription(){
	return this->description;
}

void NPC::setDescription(std::string description){
	try{
		if(description.length() == 0){
			throw ("NPC description cannot be blank.");
		}
	}
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	this->description = description;
}

void NPC::messageAdder(std::string message){
	this->messages.push_back(message);
}

std::string NPC::messageGetter(){
	if(message_num == (this->messages.size() - 1)){
		return this->messages[this->message_num];
	}
	this->message_num++;
	return this->messages[this->message_num - 1];
}

