#ifndef CLASS_LOCATION
#define CLASS_LOCATION

#include <string>
#include <iostream>
#include <vector>
#include <map>
#include "npc.hpp"
#include "item.hpp"

class Location{

	private:
		std::string name;
		std::string description;
		bool visited;
		std::vector<Item> location_items;
		std::vector<NPC> location_npc;
		std::map<std::string, Location*> location_neighbors;

	public:
		Location();
		Location(std::string name, std::string description){
                        this->setName(name);
                        this->setDescription(description);
			this->visited = false;
			this->location_items = {};
			this->location_npc = {};
			this->location_neighbors;
                }

                std::string getName(){
                        return this->name;
                }

                void setName(std::string name){
                        try{
                                if(name.length() == 0){
                                        throw ("Location name cannot be blank.");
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
                                        throw ("Location description cannot be blank.");
                                }
                        }
                        catch(char const* e){
                                std::cout << "Exception: " << e << std::endl;
                                return;
                        }
                        this->description = description;
                }

		std::map<std::string, Location*> get_locations(){
			return this->location_neighbors;
		}

		void add_location(std::string direction, Location* location){
			try{
                                if(direction.length() == 0){
                                        throw ("Neighbor direction cannot be blank.");
                                }
				if(this->location_neighbors.count(direction) > 0){
					throw ("Already a neighbor in that direction.");
				}
                        }
                        catch(char const* e){
                                std::cout << "Exception: " << e << std::endl;
                                return;
                        }
			this->location_neighbors.emplace(direction, location);
		}

		void add_npc(NPC npc){
			this->location_npc.push_back(npc);
		}

		std::vector<NPC> get_npc(){
			return this->location_npc;
		}

		void add_item(Item item){
			this->location_items.push_back(item);
		}

		std::vector<Item> get_items(){
			return this->location_items;
		}

		void set_visited(){
			this->visited = true;
		}

		bool get_visited(){
			return this->visited;
		}

		void printDetails(){

			// Prints locations name and description
			std::cout << this->name << " - " << this->description \
			<< std::endl << std::endl;
			
			// If there is any NPC's in the room, prints there names
		       	if(this->location_npc.size() > 0){
				std::cout << "You see the following NPCs:" << std::endl;
				for(int i = 0; i < this->location_npc.size(); i++){
					std::cout << "	- " << this->location_npc[i].getName() << \
					std::endl << std::endl;
				}
			}
			
			// If there are any items in the room, prints there names
			if(this->location_items.size() > 0){
				std::cout << "You see the following Items:" << std::endl;
				for(int i = 0; i < this->location_items.size(); i++){
                                	std::cout << "	- " << this->location_items[i].getName() << \
					std::endl << std::endl;
				}
                        }
			
			// If there are any neighbors, prints there direction and name
			if(this->location_neighbors.size() > 0){
				std::cout << "You can go in the following Directions:" << std::endl;
                        	for(auto i : this->location_neighbors){
					std::cout << "	- " << i.first << " - " << \
					i.second->getName();

					if(i.second->get_visited() == true){
						std::cout << " (Visited)";
					}
					std::cout << std::endl;
				}
			}
		}

};
#endif
