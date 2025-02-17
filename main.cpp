#include "item.hpp"
#include "npc.hpp"
#include "location.hpp"

int main(){
        Item rusty_nail("Cup of joe", "Cup of coffee, sill steaming.", 100, 200);
	NPC steve("Steve", "A tall lanky man.");
        rusty_nail.printDetails();
	steve.messageAdder("Hello, my name is Steve.");
	steve.messageAdder("How my I help you today.");
	steve.printDetails();
	std::cout << steve.messageGetter() << std::endl << steve.messageGetter() << std::endl;
	Location library("Library", "A place of studying");
	library.add_item(rusty_nail);
	library.add_npc(steve);
	library.printDetails();
	Location observatory("Observatory", "A place to keep an eye on the heavens.");
	library.add_location("West", &observatory);
	library.printDetails();
	observatory.set_visited();
	library.printDetails();
	return 0;
        	
}
