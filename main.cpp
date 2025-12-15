#include <iostream>
#include "Registre.h"
#include "Registres.h"
#include "input_manager.h"
#include "registers_with_sorter.h"
#include "registers_manager.h"
#include <sstream>
#include <fstream>
#include <vector>
#include <chrono>
using namespace std;
class crono
{
  chrono::time_point<chrono::high_resolution_clock> start_clock = {};

public:
  void start_timer()
  {
    start_clock = chrono::high_resolution_clock::now();
  }
  void stop_timer()
  {
    chrono::time_point<chrono::high_resolution_clock> end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start_clock).count();
    cout << "Time: " << duration << "ms" << endl;
  }
};
void search_interval(crono &timer, Registres &registres_manager, InputManager &input)
{
  input.menu_interval();
  cout << "Saving to file:" << "\n";
  timer.start_timer();
  registres_manager.save_interval(input.get_start(), input.get_end());
  timer.stop_timer();
}
void search_count(crono &timer, Registres &registres_manager, InputManager &input)
{
  input.menu_count();
  cout << "Saving to file:" << "\n";
  timer.start_timer();
  registres_manager.save_count(input.get_start(), input.get_count());
  timer.stop_timer();
}

int main()
{
  InputManager input_manager;
  crono timer;
  cout << "Fetching data and sorting" << "\n";
  timer.start_timer();
  // Select a manager:
  RegistersWithSorter registeres;
  // RegistersManager registres;
  timer.stop_timer();
  cout << "Search count or interval" << "\n";
  cout << "1) count" << "\n";
  cout << "2) interval" << "\n";
  int opt = InputManager::get_inp(1, 2);
  if (opt == 1)
    search_count(timer, registeres, input_manager);
  if (opt == 2)
    search_interval(timer, registeres, input_manager);
  return 0;
}