/*
 * Chase Sloma 3/2/25
 *
 * Contains all the methods and variables related to the NPC Class.
 * Will be used by the game file in order to pull and set NPC info
 * for locations.
 *
 */

#ifndef CLASS_NPC
#define CLASS_NPC

#include <string>
#include <iostream>
#include <stdexcept>
#include <vector>

class NPC{

	private:
		std::string name; // Name of the NPC
		std::string description; // Description of the NPC
		int message_num; // What message number this NPC is
				 // on in its messages vector 
		std::vector<std::string> messages; // Hold all of the dialogue for
						   // this NPC. Conversation starts at
						   // index 0. Then moves up after 
						   // each Getter call.

	public:
		/*
		 * Class initializer. name, and description are set using there repective
		 * setters with the string as a parameter. message_num is set to 0, and 
		 * messages is set with no values. 
		 */
		NPC(std::string name, std::string description);
		
		/*
		 * ostream setter for an NPC. Returns the os in the form of 
		 * npc.name: npc:description
		 */
		friend std::ostream& operator<<(std::ostream& os, const NPC& obj){
                        os << obj.name << ": " << obj.description << std::endl;
                        return os;
                }
		
		/*
                 * Getter for items name. Takes no parameters and returns the name
                 * of the item as a string.
                 */
		std::string getName();
		
		/*
                 * Setter for item name.Takes in a string and does not return anything.
                 * If name is blank throws an exception. Else, sets the items name
                 * to the string value.
                 */
                void setName(std::string name);

		/*
                 * Getter for the item's description. Takes no parameters, and returns
                 * the items description as a string.
                 */
                std::string getDescription();

                /*
                 * Setter for item's description. Takes in a string and does not return
                 * anything. If description is blank, throws an exception. Else, sets
                 * item description to the string value.
                 */
		void setDescription(std::string description);
		
		/*
		 * Setter for this NPC's messages. Takes in a string as a parameter, 
		 * but returns nothing. Instead of setting the whole variable to the 
		 * message it adds this message to the end of the vector of messages.
		 */
		void messageAdder(std::string message);
		
		/*
		 * Getter for this NPC's messages. Takes no parameters and returns 
		 * a message in the form of a string. Starts from index 0. The variable
		 * message_num is used in order to know where in the vector the next
		 * message we should pull is located.
		 */
		std::string messageGetter();
		
		/*
		 * Getter for this NPC's message_num. Takes in no parameters and
		 * returns the message_num as an int. 
		 * Added this method in order to know when to recieve gifts from
		 * certain NPC's when talking with them.
		 */
		int get_message_num();

};
#endif
