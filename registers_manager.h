#ifndef REGISTERS_MANAGER
#define REGISTERS_MANAGER
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include "Registre.h"
#include "Registres.h"
using std::vector, std::string;
typedef std::stringstream ss;
typedef std::ifstream read_file;
class RegistersManager : public Registres
{
private:
  vector<Registre> state;
  size_t search_index(time_t = -1);

public:
  void save_interval(time_t, time_t = -1);
  void save_count(time_t, int);
  static void print(RegistersManager &registers, int max = -1, int start = 0)
  {
    if (max < 0)
      max = registers.state.size();
    else
      max = start + max;
    for (int i = start; i < max; i++)
    {
      Registre &current = registers.state[i];
      cout << current.get_data() << endl;
    }
    cout << endl;
  }
  void insert_registre(string inp)
  {
    Registre new_val = Registre(inp);
    size_t l = 0, r = state.size() - 1;
    size_t mid;
    if (state.back().get_stamp() < new_val.get_stamp())
    {
      state.push_back(std::move(new_val));
      return;
    }
    while (l < r)
    {
      mid = (r + l) / 2;
      if (state[mid].get_stamp() < new_val.get_stamp())
      {
        l = mid + 1;
      }
      else
      {
        r = mid;
      }
    }
    state.insert(state.begin() + l, std::move(new_val));
  };
  RegistersManager();
};
RegistersManager::RegistersManager() : Registres()
{
  ifstream txt("bitacora.txt");
  string line;
  state.reserve(20000);
  while (getline(txt, line))
  {
    this->insert_registre(line);
  }
}
size_t RegistersManager::search_index(time_t key)
{
  if (key > state.back().get_stamp())
    throw runtime_error("Invalid key");

  size_t l = 0, r = state.size() - 1;
  size_t mid;
  while (l < r)
  {
    mid = (r + l) / 2;
    if (state[mid].get_stamp() < key)
    {
      l = mid + 1;
    }
    else
    {
      r = mid;
    }
  }
  return l;
}
void RegistersManager::save_interval(time_t start, time_t end)
{
  size_t starting_index, end_index;
  try
  {
    starting_index = search_index(start);
    if (end < 0)
      end_index = state.size() - 1;
    else
      end_index = search_index(end);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return;
  }
  ofstream file("outfile.txt");
  for (; starting_index <= end_index; starting_index++)
  {
    file << state[starting_index].get_data();
    file << "\n";
  }
  file.close();
}
void RegistersManager::save_count(time_t start, int count)
{
  size_t starting_index;
  try
  {
    starting_index = search_index(start);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return;
  }
  ofstream file("outfile.txt");
  count += starting_index;
  if (count > state.size())
    count = state.size();
  for (; starting_index < count; starting_index++)
  {
    file << state[starting_index].get_data();
    file << "\n";
  }
  file.close();
}

#endif