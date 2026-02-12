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

    int p = input.find(" ");
    std:string command = input.substring(0,p);
    std:string params = input.substring(p,input.length());
    
    switch(command){
      case "exit":
        return 0;
      case "echo":
        std::cout << params << "\n";
      default:
        std::cout << command << ": command not found" << std::endl;
    }
  }
}
