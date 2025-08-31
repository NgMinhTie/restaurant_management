
#include <iostream>
#include <fstream>
#include <string>
#include <math.h>
#include<vector>
#include<map>
#include<stack>
#include<queue>
#include<list>
#include <utility> 
#include <algorithm>

#ifndef MAIN_H
#define MAIN_H
using namespace std;

ofstream solution;
int COUNTDELETE = 0;


//* LỆNH LAPSE
vector<pair<char, int>> freq_LAPSE;         
int result_LAPSE;  //! kết quả sau mỗi lần tính thôi                          
string root_LAPSE;   


//* LỆNH KOKUSEN
vector<int> number_KOKUSEN;
vector<string> root_before_KOKUSEN; 
vector<string> root_after_KOKUSEN; 


//* LỆNH KEITEIKEN
vector<pair<int, int>> Heap_before_KEITEIKEN;
vector<pair<int, int>> Heap_after_KEITEIKEN;

vector<string> customers_before_KEITEIKEN;
vector<string> customers_after_KEITEIKEN;








#endif



