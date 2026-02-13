#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  while(true){
    std::cout << "$ ";

    std::string input;
    std::getline(std::cin, input);

    int split = input.find(" ");
    std::string command = input.substr(0,split);
    std::string args = input.substr(split+1,input.length());
    
    if(input=="exit"){
      return 0;
    }

    if(command == "echo"){
      std::cout << args << std::endl;
    }
    else if(command == "type"){
      if(args == "exit" || args == "echo" || args == "type"){
        std::cout << args << " is a shell builtin" << std::endl;
      }
      else{
        std::cout << args << ": not found" << std::endl;
      }
    }
    else{
      std::cout << input << ": command not found" << std::endl;
    }
  }
}