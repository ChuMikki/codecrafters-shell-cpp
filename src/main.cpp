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
   
    if(input == "exit"){
      return 0;
    }

    if(input.substr(0,4)=="echo"){
      std::string text = input.substr(5,input.length());
      std::cout << text << std::endl;
    }
    else{
    std::cout << input << ": command not found" << std::endl;
    }
  }
}