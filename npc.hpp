#ifndef CLASS_NPC
#define CLASS_NPC

#include <string>
#include <iostream>
#include <stdexcept>
#include <vector>

class NPC{

	private:
		std::string name;
		std::string description;
		int message_num;
		std::vector<std::string> messages;

	public:
		NPC(std::string name, std::string description);

		friend std::ostream& operator<<(std::ostream& os, const NPC& obj){
                        os << obj.name << ": " << obj.description << std::endl;
                        return os;
                }

		std::string getName();

                void setName(std::string name);

                std::string getDescription();

                void setDescription(std::string description);

		void messageAdder(std::string message);
		
		std::string messageGetter();

};
#endif
