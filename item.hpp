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
		Item(std::string name, std::string description, int calories, float weight);

		friend std::ostream& operator<<(std::ostream& os, const Item& obj){
			os << obj.name << " (" << obj.calories << " calories) - " \
        		<< obj.weight << "lb - " << obj.description << std::endl;
        		return os;
		}

		std::string getName();

		void setName(std::string name);

		std::string getDescription();

		void setDescription(std::string description);

		int getCalories();

		void setCalories(int calories);

		float getWeight();

		void setWeight(float weight);
};

#endif

