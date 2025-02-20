#include "item.hpp"

Item::Item(std::string name, std::string description, int calories, float weight){
	this->setName(name);
	this->setDescription(description);
	this->setCalories(calories);
	this->setWeight(weight);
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

int Item::getCalories(){
	return this->calories;
}

void Item::setCalories(int calories){
	try{
		if(typeid(calories) != typeid(int)){
			throw ("Calories must be a integer.");
		}
		if(calories < 0 || calories > 1000){
			throw ("Calories must be at least 0, but no more than 1000.");
		}
	}
	catch(char const* e){
		std::cout << "Exception: " << e << std::endl;
		return;
	}
	this->calories = calories;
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
