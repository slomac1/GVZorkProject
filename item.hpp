#ifndef CLASS_ITEM
#define CLASS_ITEM

#include <string>
#include <iostream>
#include <stdexcept>

class Item{

	private:
		std::string name;
		std::string description;
		int calories;
		float weight;

	public:
		Item(std::string name, std::string description, int calories, float weight){
			this->setName(name);
			this->setDescription(description);
			this->setCalories(calories);
			this->setWeight(weight);
		}
		
		std::string getName(){
			return this->name;
		}

		void setName(std::string name){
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

		std::string getDescription(){
			return this->description;
		}

		void setDescription(std::string description){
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

		int getCalories(){
			return this->calories;
		}

		void setCalories(int calories){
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

		float getWeight(){
			return this->weight;
		}

		void setWeight(float weight){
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

		void printDetails(){
			std::cout << this->getName() << " (" << this->getCalories() << \
			" calories) - "	<< this->getWeight() << "lb - " << this->getDescription() \
			<< std::endl;
}


};

#endif

