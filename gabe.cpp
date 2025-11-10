#include <algorithm> 
#include <iostream>
#include <fstream>
#include <map>
#include <unordered_map>
#include <string>
#include <vector>
#include <utility>
#include <chrono>

using std::cout;
using std::ifstream;
using std::map;
using std::unordered_map;
using std::string;
using std::pair;
using std::vector;
using std::sort;

using namespace std::chrono;


//redblack tree
//key=string, value=int
typedef map<string, int> rb; 

//hash table
//key=string, value=int
//(c++ knows how to hash strings)
//in general, one must provide a hash function (later)
typedef unordered_map<string, int> ht; 

typedef pair<string, int> str_int_pair;
typedef vector<pair<string, int>> frequencies;

//remove punct characters from string
//not necessarily efficient
void remove_punct(string& s) {
  for (int i=s.size()-1; i>=0; i--)
    if (ispunct(s[i]))
      s.erase(i,1);
}

//showing alternative ways to insert
void insert_rb(rb& tree, const string& s) {
  rb::iterator it = tree.find(s); //it points to object in tree
  if (it != tree.end()) //if found
    it->second++; //increment the count
  else
    tree.insert(str_int_pair(s,1)); //insert with initial count of 1
  
  /* alternative code (the power of operator overloading!
  tree[s]++; 
  */
}

void insert_ht(ht& table, const string& s) {
  //same as above
  table[s]++;
}

bool compare_freq(const str_int_pair& a, const str_int_pair& b) {
  return a.second > b.second; //descending order (highest frequency first)
}


int main() {
  rb tree;
  ht table;
  frequencies freq;
    
  string s;
  vector<string> mystrings;
  vector<int> a;
  //get all strings from file
  ifstream myfile("romeo.txt");
  while (!myfile.eof()) {
    myfile>>s;
    remove_punct(s);
    mystrings.push_back(s);
  }
  myfile.close();

  //insert and time the operations
  auto start = high_resolution_clock::now();
  for (int i=0; i<mystrings.size(); i++)
    table[mystrings[i]]++; //<--- change to tree to try redblack tree
  auto end = high_resolution_clock::now();

  //observe the order of strings in the output for tree and for table
  //what do you see?
  //range based loops, new C++, python like :)

  // Commenting out the printing of all the words freqencies 
  /*
  for (auto& x: tree) 
    cout<<x.first<<' '<<x.second<<'\n';

  for (auto& x: table) 
    cout<<x.first<<' '<<x.second<<'\n';
  */

  /* alternative using iterators
  rb::iterator tree_it = tree.begin();
  while (tree_it != tree.end()) {
    cout<<tree_it->first<<' '<<tree_it->second<<'\n';
    tree_it++;
  }

  */
  ht::iterator table_it = table.begin();
  while (table_it != table.end()) {
    // cout<<table_it->first<<' '<<table_it->second<<'\n';
    freq.emplace_back(table_it->first, table_it->second);
    table_it++;
  }
  sort(freq.begin(), freq.end(), compare_freq);

  // Print top 10 most frequent words
  for (int i = 0; i < 20 && i < freq.size(); i++) {
      cout << freq[i].first << ' ' << freq[i].second << '\n';
  }
  
  
  //time it took to insert all strings
  // cout<<"duration: "<<(duration_cast<microseconds>(end - start).count());
  
}
 


// 5,051 with hash table - out of order
// 25,549 with RB tree - words output in order
