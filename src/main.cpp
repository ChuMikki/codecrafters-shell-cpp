#include <iostream>
#include <string>
#include <cstdlib>
#include <filesystem>
#include <sys/stat.h>
#include <stdio.h>

void echo(std::string args);
void type(std::string args);
void runExe(std::string args);

std::filesystem::path searchPath(std::string key);
bool isExe(std::string file, std::string dir);

std::filesystem::path emptyDir = "";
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
    else{
      if(searchPath(command) != emptyDir){
        runExe(input);
      }
      else{  
      std::cout << input << ": command not found" << std::endl;
      }
    }
  }
}

//shell commands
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
  if(exePath != emptyDir){
    std::cout << args << " is " << exePath << std::endl;
    return;
  }
  
  std::cout << args << ": not found" << std::endl;
}

void runExe(std::string args){
  FILE *fp;
  char buffer[1024]; 
  fp = popen(args.c_str(), "r");
  if (fp == NULL) {  
    perror("popen");
    return;  
  }
  while (fgets(buffer, sizeof(buffer), fp) != NULL) {  
    printf("%s", buffer);  
  }
  pclose(fp);   
}


//sub-routines
std::filesystem::path searchPath(std::string key){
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
  if(isExe(key, finalDir)){
      return (finalDir/key);
  }
  
  return emptyDir;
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