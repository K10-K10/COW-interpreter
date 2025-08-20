#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cstdlib>

std::string cow_to_bf(const std::string &code)
{
  std::map<std::string, char> dict = {
      {"moO", '>'},
      {"mOo", '<'},
      {"MoO", '+'},
      {"MOo", '-'},
      {"oom", ','},
      {"OOM", '.'},
      {"MOO", '['},
      {"moo", ']'},
      {"mOO", '*'},
      {"OOO", '0'},
      {"MMM", '#'},
      {"Moo", '?'}};

  std::string bf;
  for (size_t i = 0; i + 2 < code.size();)
  {
    std::string token = code.substr(i, 3);
    if (dict.count(token))
    {
      bf.push_back(dict[token]);
      i += 3;
    }
    else
    {
      i++;
    }
  }
  return bf;
}
void run_cow(const std::string &code)
{
  std::vector<unsigned char> tape(30000, 0);
  size_t ptr = 15000;
  std::map<int, int> loop_map;
  std::vector<int> stack;
  int Register = -1;

  for (int i = 0; i < (int)code.size(); i++)
  {
    if (code[i] == '[')
      stack.push_back(i);
    else if (code[i] == ']')
    {
      int open = stack.back();
      stack.pop_back();
      loop_map[open] = i;
      loop_map[i] = open;
    }
  }

  for (int i = 0; i < (int)code.size(); i++)
  {
    switch (code[i])
    {
    case '>':
      ptr++;
      break;
    case '<':
      ptr--;
      break;
    case '+':
      tape[ptr]++;
      break;
    case '-':
      tape[ptr]--;
      break;
    case '.':
      std::cout << (char)tape[ptr];
      break;
    case ',':
      tape[ptr] = std::cin.get();
      break;
    case '[':
      if (!tape[ptr])
        i = loop_map[i];
      break;
    case ']':
      if (tape[ptr])
        i = loop_map[i];
      break;

    case '*':
    {
      unsigned char v = tape[ptr];
      switch (v)
      {
      case 62:
        ptr++;
        break; // '>'
      case 60:
        ptr--;
        break; // '<'
      case 43:
        tape[ptr]++;
        break; // '+'
      case 45:
        tape[ptr]--;
        break; // '-'
      case 46:
        std::cout << (char)tape[ptr];
        break; // '.'
      case 44:
        tape[ptr] = std::cin.get();
        break; // ','
      case 48:
        tape[ptr] = 0;
        break; // '0'
      case 35: // '#'
        if (Register == -1)
          Register = tape[ptr];
        else
        {
          tape[ptr] = Register;
          Register = -1;
        }
        break;
      case 63: // '?'
        if (tape[ptr] == 0)
          tape[ptr] = std::cin.get();
        else
          std::cout << (char)tape[ptr];
        break;
      default:
        break;
      }
      break;
    }

    case '0':
      tape[ptr] = 0;
      break;
    case '#':
      if (Register == -1)
        Register = tape[ptr];
      else
      {
        tape[ptr] = Register;
        Register = -1;
      }
      break;

    case '?':
      if (tape[ptr] == 0)
        tape[ptr] = std::cin.get();
      else
        std::cout << (char)tape[ptr];
      break;
    }
  }
  std::cout << std::endl;
}

int main(int argc, char **argv)
{
  if (argc != 2)
  {
    std::cerr << "Usage: " << argv[0] << " file.cow" << std::endl;
    return 1;
  }

  std::ifstream file(argv[1]);
  if (!file.is_open())
  {
    std::cerr << "Cannot open file: " << argv[1] << std::endl;
    return 1;
  }

  std::string raw, line;
  while (std::getline(file, line))
    raw += line + " ";

  std::string code = cow_to_bf(raw);
  run_cow(code);
  std::cout << std::endl;
  return 0;
}
