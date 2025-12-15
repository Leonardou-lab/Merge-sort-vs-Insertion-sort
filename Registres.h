#ifndef REGISTRES_M
#define REGISTRES_M
#include <iostream>
#include <filesystem>
using namespace std; 
class Registres
{
private:
  /* data */
public:
  Registres()
  {
    if (!filesystem::exists("bitacora.txt"))
    {
      cout << "Error: Program dosen't have access to bitacora.txt" << endl;
      exit(1);
    }
  };
  virtual void save_interval(time_t, time_t = -1) = 0;
  virtual void save_count(time_t, int = 1) = 0;
  virtual void insert_registre(string) = 0;
};
#endif