#ifndef REGISTERS_WITH_H
#define REGISTERS_WITH_H
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include "Registre.h"
#include "Registres.h"

class RegistersWithSorter : public Registres // Hereda la interfaz base 
{

private:
  void merge(size_t, size_t, size_t);
  void sort();
  void sort(size_t, size_t);
  size_t search_index(time_t = -1);

public:
  vector<Registre> state; //almacen ordenado
  static void print(RegistersWithSorter &, int, int); // mostrar en terminal los resultados 
  RegistersWithSorter(); // sector que carga y ordena

  //operaciones principales
  void insert_registre(string); 
  void save_interval(time_t, time_t = -1);
  void save_count(time_t, int);
};

//Devuelve el primer indice cuyo sello de tiempo >= key 
size_t RegistersWithSorter::search_index(time_t key)
{
  // verifica que key sea mayor al ultimo de otra manera es error
  if (key > state.back().get_stamp()) 
    throw runtime_error("Invalid key");


  // Hace el Binary search 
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
  return l; // retorna a la posicion como encontrada 
}
void RegistersWithSorter::save_interval(time_t start, time_t end)
{
  size_t starting_index, end_index; // se guardan los indices del inicio y fin
  try
  {
    starting_index = search_index(start); // regresa el primer registro de fecha
    if (end < 0)
      end_index = state.size() - 1; // si el final es menor a cero regresa el ultimo registro 
    else
      end_index = search_index(end); // otherwise regresa el final deseado 
  }

  // manejo de errores, si no esta la fecha dentro del rango imprime error y se detiene la funcion
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return;
  }

  // crea un archivo llamado outfile para guardar el resultado 
  ofstream file("outfile.txt");
  for (; starting_index <= end_index; starting_index++)
  {
    file << state[starting_index].get_data();
    file << "\n";
  }
  file.close();
}

void RegistersWithSorter::save_count(time_t start, int count)
{
  size_t starting_index;
  try
  {
    starting_index = search_index(start); //llama a search index para encontrar el primer registro, es decir el ultimo de la lista 
  }
  catch (const std::exception &e)//si no existe la fecha retorna un error 
  {
    std::cerr << e.what() << '\n';
    return;
  }
  ofstream file("outfile.txt");


  count += starting_index;// calcula el indice final  y hace una condicion de que si se excede el tamaño del vector se ajusta el limite 
  if (count > state.size())
    count = state.size();
  for (; starting_index < count; starting_index++)
  {
    file << state[starting_index].get_data();
    file << "\n";
  }
  file.close();
}


RegistersWithSorter::RegistersWithSorter() : Registres()
{
  ifstream txt("bitacora.txt");
  string line;
  state.reserve(20000); //evita el resising del vector 
  while (getline(txt, line))
  {
    state.emplace_back(line);
  }
  this->sort();
};
void RegistersWithSorter::sort()
{
  size_t l = 0, r = state.size() - 1;
  if (l >= r)
    return;
  size_t mid = l + (r - l) / 2;
  sort(l, mid), sort(mid + 1, r);
  merge(l, mid, r);
};
void RegistersWithSorter::sort(size_t l, size_t r)
{
  if (l >= r)
    return;
  size_t mid = l + (r - l) / 2;
  sort(l, mid), sort(mid + 1, r);
  merge(l, mid, r);
};
void RegistersWithSorter::merge(size_t l, size_t mid, size_t r)
{
  int size_l = mid - l + 1, size_r = r - mid;
  vector<Registre> left(size_l), right(size_r);
  for (int i = 0; i < size_l; i++)
    left[i] = state[l + i];
  for (int i = 0; i < size_r; i++)
    right[i] = state[mid + 1 + i];
  int i = 0, j = 0, k = l;
  while (i < left.size() && j < right.size())
  {
    if (left[i].get_stamp() < right[j].get_stamp())
    {
      state[k++] = left[i++];
    }
    else
    {
      state[k++] = right[j++];
    }
  }
  while (i < size_l)
    state[k++] = left[i++];
  while (j < right.size())
    state[k++] = right[j++];
}
void RegistersWithSorter::print(RegistersWithSorter &registers, int max = -1, int start = 0)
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
void RegistersWithSorter::insert_registre(string new_val)
{
  state.emplace_back(new_val);
  this->sort();
}
#endif