#ifndef CLASS_ITEM
#define CLASS_ITEM

#include <string>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <functional>

class Item{

	private:
		std::string name;
		std::string description;
		int mana;
		float weight;
		std::vector<Item> item_contents;
		bool breakable;

	public:
		Item(std::string name, std::string description, int mana, float weight, bool breakable);

		friend std::ostream& operator<<(std::ostream& os, const Item& obj){
			os << obj.name << " (" << obj.mana << " mana) - " \
        		<< obj.weight << "lb - " << obj.description << std::endl;
        		return os;
		}

		std::string getName();

		void setName(std::string name);

		std::string getDescription();

		void setDescription(std::string description);

		int getMana();

		void setMana(int mana);

		float getWeight();

		void setWeight(float weight);

		std::vector<Item> get_items();

		void add_item(Item item);

		bool get_breakable();
		
		void remove_item(int index);
};

#endif

