#ifndef CLASS_LOCATION
#define CLASS_LOCATION

#include <functional>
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
		std::map<std::string, std::reference_wrapper<Location>> location_neighbors;

	public:
		Location(std::string name, std::string description);

		friend std::ostream& operator<<(std::ostream& os, Location& obj){
                        // Prints locations name and description
                        os << obj.name << " - " << obj.description \
                        << std::endl << std::endl;

                        // If there is any NPC's in the room, prints there names
                        if(obj.location_npc.size() > 0){
                                os << "You see the following NPCs:" << std::endl;
                                for(int i = 0; i < obj.location_npc.size(); i++){
                                        os << "  - " << obj.location_npc[i] << \
                                        std::endl << std::endl;
                                }
                        }
			else{
				os << "You are alone." << std::endl << std::endl;
			}

                        // If there are any items in the room, prints there names
                        if(obj.location_items.size() > 0){
                                os << "You see the following Items:" << std::endl;
                                for(int i = 0; i < obj.location_items.size(); i++){
                                        os << "  - " << obj.location_items[i] << \
                                        std::endl << std::endl;
                                }
                        }
			else{
				os << "There are no items in this location." << std::endl << std::endl;
			}

                        // If there are any neighbors, prints there direction and name
                        if(obj.location_neighbors.size() > 0){
                                os << "You can go in the following Directions:" << std::endl;
                                for(auto& j : obj.location_neighbors){
                                        os << "  - " << j.first << " - " << \
                                        j.second.get().getName();

                                        if(j.second.get().get_visited() == true){
                                                os << " (Visited)";
                                        }
                                        os << std::endl;
                                }
                        }
			return os;
                }

                std::string getName();

                void setName(std::string name);

                std::string getDescription();

                void setDescription(std::string description);

		std::map<std::string, std::reference_wrapper<Location>> get_locations();

		void add_location(std::string direction,Location& location);

		void add_npc(NPC npc);

		std::vector<NPC>& get_npc();

		void add_item(Item item);

		std::vector<Item>& get_items();

		void remove_item(int index);

		void set_visited();

		bool get_visited();

};
#endif
