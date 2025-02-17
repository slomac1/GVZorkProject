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
		NPC(std::string name, std::string description){
			this->setName(name);
			this->setDescription(description);
			this->message_num = 0;
			this->messages = {};
		}

		std::string getName(){
                        return this->name;
                }

                void setName(std::string name){
                        try{
                                if(name.length() == 0){
                                        throw ("NPC name cannot be blank.");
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
                                        throw ("NPC description cannot be blank.");
                                }
                        }
                        catch(char const* e){
                                std::cout << "Exception: " << e << std::endl;
                                return;
                        }
                        this->description = description;
                }

		void messageAdder(std::string message){
			this->messages.push_back(message);
		}
		
		std::string messageGetter(){
			if(message_num == (this->messages.size() - 1)){
				return this->messages[this->message_num];
			}
			this->message_num++;
			return this->messages[this->message_num - 1];
		}

		void printDetails(){
			std::cout << this->getName() << ": " << this->getDescription() << std::endl;
		}
};
#endif
