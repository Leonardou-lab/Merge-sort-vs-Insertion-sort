#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H
#include <iostream>
#include <iomanip>
#include <chrono>
#include <sstream>
using namespace std;
using chrono::system_clock;
void clear()
{
  std::cout << "\x1b[2J\x1b[H" << std::endl;
  cout.clear();
}
class InputManager
{
  tm start_interval = {}, end_interval = {};
  bool is_leap = false;
  size_t count = 1;

public:
  InputManager()
  {
    time_t now = system_clock::to_time_t(system_clock::now());
    time_t year = localtime(&now)->tm_year;
    start_interval.tm_year = year;
    end_interval.tm_year = year;
    start_interval.tm_mday = 1;
    end_interval.tm_mday = 1;
    if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
    {
      is_leap = true;
    }
  };
  size_t get_count() { return count; };
  time_t get_start()
  {
    return mktime(&start_interval);
  }
  time_t get_end()
  {
    return mktime(&end_interval);
  }
  static int get_inp()
  {
    string opt;
    while (true)
    {
      cin >> opt;
      if (opt == "q")
        return -1;
      try
      {
        stoi(opt);
      }
      catch (const std::exception &_)
      {
        cout << "Error in value type";
        continue;
      }
      return stoi(opt);
    }
  }
  static int get_inp(int min, int max)
  {
    string opt;
    if (max < 0)
      max = numeric_limits<int>::max();
    while (true)
    {
      cin >> opt;
      if (opt == "q")
        return -1;
      try
      {
        stoi(opt);
      }
      catch (const std::exception &_)
      {
        cout << "Error in value type";
        return -2;
      }
      int val = stoi(opt);
      if (val > max || val <= 0)
      {
        cout << "Value out of range" << endl;
        continue;
      }
      return val;
    }
  }

  static void menu_print()
  {
    cout << "1) change start" << "\n";
    cout << "2) change end" << "\n";
    cout << "3) change month" << "\n";
    cout << "4) change day" << "\n";
    cout << "5) change hour" << "\n";
    cout << "q) save to file / exit" << "\n";
  }
  void menu_interval()
  {
    clear();
    tm *changing = nullptr;
    while (true)
    {
      cout << "Changing:" << (changing == nullptr ? "" : (changing == &start_interval ? "start" : "end")) << "\n";
      menu_print();
      print_saved_values();
      int opt = get_inp();
      if (opt == -1)
        break;
      if (opt > 2 && changing == nullptr)
      {
        clear();
        cout << "You need to specify a change" << "\n";
        continue;
      }
      switch (opt)
      {
      case 1:
        changing = &start_interval;
        clear();
        break;
      case 2:
        changing = &end_interval;
        clear();
        break;
      case 3:
      {
        clear();
        cout << "(1-12)" << endl;
        int month = get_inp();
        if (month < 0)
          continue;
        if (month > 12)
        {
          cout << "Not valid month" << endl;
          continue;
        }
        changing->tm_mday = 0;
        changing->tm_mon = month - 1;
        break;
      }
      case 4:
      {
        clear();
        cout << "(1-31)" << endl;
        int day = get_inp();
        if (day <= 0)
          continue;
        if (day > 31)
        {
          cout << "Not valid day" << endl;
          continue;
        }
        if (changing->tm_mon == 1 && day > 28)
        {
          if (day == 29 && !is_leap)
          {
            clear();
            cout << "Error day of frebruary" << "\n";
            continue;
          }
          changing->tm_mday = day;
          continue;
        }
        if (day == 31)
        {
          chrono::year_month ym = chrono::year{changing->tm_year + 1900} / chrono::month{changing->tm_mon + (unsigned)1};
          // Get the last day of that month
          chrono::year_month_day_last last = ym / chrono::last;
          if (last.day() != chrono::day{31})
          {
            cout << "Error in day month is a 30 day" << "\n";
            continue;
          }
        }
        changing->tm_mday = day;
        break;
      }
      case 5:
      {
        clear();
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string opt;
        print_saved_values();
        cout << "HH or HH:MM or HH:MM:SS" << "\n";
        getline(cin, opt);
        stringstream ss(opt);
        if (opt.find(':') == string::npos)
        {
          ss >> get_time(changing, "%H");
          continue;
        }
        if (std::count(opt.begin(), opt.end(), ':') > 1)
        {
          ss.clear();
          ss.str(opt);
          ss >> get_time(changing, "%H:%M:%S");
        }
        else
        {
          ss.clear();
          ss.str(opt);
          ss >> get_time(changing, "%H:%M");
          if (ss.fail())
            cout << "Error: adding hour" << "\n";
        }
        break;
      }
      default:
        break;
      }
    }
  }
  void menu_count()
  {
    clear();
    while (true)
    {
      print_saved_values(&start_interval);
      cout << "count: " << count << endl;
      cout << "1) change month" << "\n";
      cout << "2) change day" << "\n";
      cout << "3) change hour" << "\n";
      cout << "4) change count" << "\n";
      cout << "q) save to file / exit" << "\n";
      int opt = get_inp(1, 4);
      if (opt < 0)
        break;
      switch (opt)
      {
      case 1:
      {
        clear();
        cout << "(1-12)" << endl;
        int month = get_inp();
        if (month < 0)
          continue;
        if (month > 12)
        {
          cout << "Not valid month" << endl;
          continue;
        }
        start_interval.tm_mday = 0;
        start_interval.tm_mon = month - 1;
        break;
      }
      case 2:
      {
        clear();
        cout << "(1-31)" << endl;
        int day = get_inp();
        if (day <= 0)
          continue;
        if (day > 31)
        {
          cout << "Not valid day" << endl;
          continue;
        }
        if (start_interval.tm_mon == 1 && day > 28)
        {
          if (day == 29 && !is_leap)
          {
            clear();
            cout << "Error day of frebruary" << "\n";
            continue;
          }
          start_interval.tm_mday = day;
          continue;
        }
        if (day == 31)
        {
          chrono::year_month ym = chrono::year{start_interval.tm_year + 1900} / chrono::month{start_interval.tm_mon + (unsigned)1};
          // Get the last day of that month
          chrono::year_month_day_last last = ym / chrono::last;
          if (last.day() != chrono::day{31})
          {
            cout << "Error in day month is a 30 day" << "\n";
            continue;
          }
        }
        start_interval.tm_mday = day;
        break;
      }
      case 3:
      {
        clear();
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string opt;
        print_saved_values();
        cout << "HH or HH:MM or HH:MM:SS" << "\n";
        getline(cin, opt);
        stringstream ss(opt);
        if (opt.find(':') == string::npos)
        {
          ss >> get_time(&start_interval, "%H");
          continue;
        }
        if (std::count(opt.begin(), opt.end(), ':') > 1)
        {
          ss.clear();
          ss.str(opt);
          ss >> get_time(&start_interval, "%H:%M:%S");
        }
        else
        {
          ss.clear();
          ss.str(opt);
          ss >> get_time(&start_interval, "%H:%M");
          if (ss.fail())
            cout << "Error: adding hour" << "\n";
        }
        break;
      }
      case 4:
      {
        clear();
        cout << "prev:" << count << "\n";
        int val = get_inp(1, -1);
        if (val > 0)
          count = val;
        break;
      }
      default:
        break;
      }
    }
  }
  void print_saved_values()
  {
    string format = "%b %d %H:%M:%S";
    cout << left << setw(5) << "start" << ": " << put_time(&start_interval, format.c_str()) << "\n";
    cout << left << setw(5) << "end" << ": " << put_time(&end_interval, format.c_str()) << "\n";
  }
  void print_saved_values(tm *val)
  {
    string format = "%b %d %H:%M:%S";
    cout << left << setw(5) << "date" << ": " << put_time(val, format.c_str()) << "\n";
  }
};
#endif