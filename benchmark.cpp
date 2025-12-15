#include <iostream>
#include "registers_manager.h"
#include "registers_with_sorter.h"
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
string cases[12] = {
    "Jul 26 11:11:03 861.3.754.41:5504 Illegal user",
    "Oct 12 11:44:25 700.81.493.71:4704 Failed password for admin",
    "Aug 2 22:17:37 385.40.24.24:6623 Failed password for root",
    "Oct 7 08:22:29 480.39.192.36:5762 Failed password for root",
    "Aug 22 13:56:55 933.37.236.54:4313 Illegal user",
    "Sep 3 04:31:38 507.41.379.94:5440 Failed password for root",
    "Oct 17 11:01:03 491.19.600.7:6411 Failed password for illegal user test",
    "Sep 26 15:11:31 365.1.572.44:6640 Failed password for illegal user test",
    "Jun 12 17:33:28 624.19.684.81:6490 Illegal user",
    "Jul 12 16:06:31 551.69.719.79:6885 Failed password for illegal user test",
    "Sep 8 03:44:17 727.52.704.98:5803 Illegal user",
    "Aug 15 07:27:57 899.63.620.31:5378 Failed password for root"};
int main()
{
  crono timer;
  // Creation
  printf("Creating the implementation with merge sort\n");
  timer.start_timer();
  RegistersWithSorter registres_withsort;
  timer.stop_timer();
  printf("Creating the implementation with manage adding\n");
  timer.start_timer();
  RegistersManager registres_withmanager;
  timer.stop_timer();
  // inserting one value
  string new_val = "Jun 29 21:45:09 956.42.443.86:4644 Failed password for illegal user test";
  printf("Inserting a value in each:\n");
  printf("Manager:\n");
  timer.start_timer();
  registres_withmanager.insert_registre(new_val);
  timer.stop_timer();
  printf("Sorter:\n");
  timer.start_timer();
  registres_withsort.insert_registre(new_val);
  timer.stop_timer();
  // Inserting multiple values
  printf("Inserting multiple values in each:\n");
  int size = 12;
  printf("Manager:\n");
  timer.start_timer();
  for (int i = 0; i < size; i++)
    registres_withmanager.insert_registre(cases[i]);
  timer.stop_timer();
  printf("Sorter:\n");
  timer.start_timer();
  for (int i = 0; i < size; i++)
    registres_withsort.insert_registre(cases[i]);
  timer.stop_timer();
  return 0;
}