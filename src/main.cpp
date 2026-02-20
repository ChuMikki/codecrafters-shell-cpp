#include <iostream>
#include <string>
#include <cstdlib>
#include <filesystem>
#include <sys/stat.h>

void echo(std::string args);
void type(std::string args);

std::string searchPath(std::string key);
bool isExe(std::string file, std::string dir);

const char* env_var_path = "PATH";
std::string PATH = getenv(env_var_path);
#ifdef _WIN32
const std::string os_pathsep = ";";
const char kPathSeparator = '\\';
#else
const std::string os_pathsep = ":";
const char kPathSeparator = '/';
#endif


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
    else if(command == "path"){
      std::cout << PATH << std::endl;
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
  bool isBuiltIn = false;
  for(int i=0; i<nbuiltIns && !isBuiltIn; i++){
    isBuiltIn = isBuiltIn || (args == builtIns[i]);
  }

  if(isBuiltIn){
    std::cout << args << " is a shell builtin" << std::endl;
    return;
  }

  std::string exePath = searchPath(args);
  if(exePath != "not found"){
    std::cout << args << " is " << exePath << std::endl;
    return;
  }
  
  std::cout << args << ": not found" << std::endl;
}

std::string searchPath(std::string key){
  int start = 0;
  int end;
  
  
  while((end = PATH.find(os_pathsep, start)) != std::string::npos){
    const std::filesystem::path dir = PATH.substr(start,end-start);
    if(isExe(key, dir)){
      return (dir/key);
    }
    start = end+1;
  }
  // routine for handling last dir that doesn't end in os_pathstep
  const std::filesystem::path finalDir = PATH.substr(start,PATH.length()-start);
  std::cout << finalDir << "\n";
  if(isExe(key, finalDir)){
      return (finalDir/key);
  }
  
  return "not found";
}

bool isExe(std::string file, std::string dir){
  struct stat fileStat;
  if(stat((dir+kPathSeparator+file).c_str(), &fileStat)<0){
      return false;
  }
  if (fileStat.st_mode & S_IXUSR){
      return true;
  }
  return false;
}