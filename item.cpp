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
	try{
		if(name.length() == 0){
			throw ("Item name cannot be blank.");
		}
	}
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}

	this->name = name;
}

std::string Item::getDescription(){
	return this->description;
}

void Item::setDescription(std::string description){
	try{
		if(description.length() == 0){
			throw ("Item description cannot be blank.");
		}
	}
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	this->description = description;
}

int Item::getMana(){
	return this->mana;
}

void Item::setMana(int mana){
	try{
		if(typeid(mana) != typeid(int)){
			throw ("Mana must be a integer.");
		}
		if(mana < 0 || mana > 1000){
			throw ("Mana must be at least 0, but no more than 1000.");
		}
	}
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	this->mana = mana;
}

float Item::getWeight(){
	return this->weight;
}

void Item::setWeight(float weight){
	try{
		if(typeid(weight) != typeid(float)){
			throw ("Weight must be a float.");
		}
		if(weight < 0 || weight > 500){
			throw ("Weight must be at least 0, but no more than 500.");
		}
	}
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}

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
