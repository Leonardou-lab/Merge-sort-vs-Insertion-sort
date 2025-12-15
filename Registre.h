#ifndef REGISTRE_H
#define REGISTRE_H
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>
using namespace std;
using chrono::system_clock;
class Registre 
{
private:
  time_t time;
  string data;

public:
  Registre(string &);
  Registre() {};
  string get_data();
  time_t get_stamp();
};
// Getters
string Registre::get_data() { return data; }
time_t Registre::get_stamp() { return time; }
Registre::Registre(string &inp)
{
  data = inp;
  string date = "", val;
  stringstream ss(inp);
  int spaces = 0;
  while (spaces <= 2 && getline(ss, val, ' '))
  {
    spaces++;
    date += (" " + val);
  }
  tm tm = {};
  // Agregar la fecha
  istringstream date_ss(date);
  date_ss >> get_time(&tm, "%b %e %H:%M:%S");
  time_t now = system_clock::to_time_t(system_clock::now());
  // Agregamos el año actual
  tm.tm_year = localtime(&now)->tm_year;
  time = mktime(&tm);
}
#endif