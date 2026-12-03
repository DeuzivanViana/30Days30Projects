#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iostream>

#include <fstream>
#include <string>
#include <string_view>
#include <queue>

enum Task
{
  COUNT_LINES,
  COUNT_WORDS,
  COUNT_BYTES,
  COUNT_CHARS,
  INVALID
};

void showError(std::string_view text)
{
  std::cerr << "[ERROR]: " << text << '\n';
}

bool isA_Flag(std::string_view chunk)
{
  return chunk.substr(0, 2) == "--";
}

void countLines(std::ifstream &target)
{
  std::size_t lines_count = 0;
  std::string line;

  while(std::getline(target, line))
  {
    lines_count++;
  }

  std::cout << lines_count << '\n';
}
void countChars(std::ifstream &target)
{
  std::size_t chars_count = 0;
  std::string line;

  while(std::getline(target, line))
  {
    chars_count += line.size();
  }

  std::cout << chars_count << '\n';
}
void countWords(std::ifstream &target)
{
  std::size_t words_count = 0;
  std::string word;

  while(std::getline(target, word))
  {
    bool is_a_word = false;
    for(char i : word)
    {
      if(!std::isalpha(i) && is_a_word)
      {
        words_count++;
        is_a_word = false;
      }
      else
      {
        is_a_word = true;
      }
    } 
  }

  std::cout << words_count << '\n';
}

void processTask(Task task, std::ifstream &target)
{
  if(task == Task::COUNT_LINES)
    countLines(target);
  else if(task == Task::COUNT_CHARS)
    countChars(target);
  else if(task == Task::COUNT_WORDS)
    countWords(target);
}
const Task parseTaskFromFlag(std::string flag)
{
  flag.erase(std::remove(flag.begin(), flag.end(), '-'), flag.end());

  if(!flag.compare("lines"))
  {
    return Task::COUNT_LINES;
  }
  else if(!flag.compare("chars"))
  {
    return Task::COUNT_CHARS;
  }
  else if(!flag.compare("words"))
  {
    return Task::COUNT_WORDS;
  }
  
  return Task::INVALID;
}

int main(int argc, char *argv[])
{
  if(argc <= 1)
  {
    showError("Invalid arguments, missing more information.");
  }

  std::ifstream target_file;
  std::queue<Task> tasks;

  for(std::size_t i = 1; i < argc; i++)
  {
    if(isA_Flag(argv[i]))
    {
      tasks.push(parseTaskFromFlag(std::string(argv[i])));
    }
    else if(!target_file.is_open())
    {
      target_file.open(argv[i]);
    }
  }

  while(!tasks.empty())
  {
    processTask(tasks.back(), target_file);
    tasks.pop();
  }

  target_file.close();

  return EXIT_SUCCESS;
}