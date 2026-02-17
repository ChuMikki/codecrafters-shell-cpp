#include <iostream>
#include <string>

void echo(std::string args);
void type(std::string args);

const int nbuiltIns = 3;
const std::string builtIns[nbuiltIns] = {"exit","echo","type"};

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
      echo(args);
    }
    else if(command == "type"){
      type(args);
    }
    else{
      std::cout << input << ": command not found" << std::endl;
    }
  }
}

void echo(std::string args){
  std::cout << args << std::endl;
}

void type(std::string args){
  bool isBuiltIn = true;
  for(int i=0; i<nbuiltIns; i++){
    isBuiltIn = isBuiltIn || args == builtIns[i];
  }

  if(isBuiltIn){
    std::cout << args << " is a shell builtin" << std::endl;
  }
  else{
    std::cout << args << ": not found" << std::endl;
  }
}