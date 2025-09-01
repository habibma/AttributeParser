#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <sstream>
using namespace std;

//  Attention: if you want to read my codes in a meaningful way, start from the "main" function down there and follow comments by their numbers

//  **  this struct is biult to hold attributes; key-value pairs
struct attr {
  string  attr_name;
  string  value;
};

// Decleration of node struct.
// my struct named node has three members to save some data related together but with different datatypes 
struct node {
  string        tag_name;
  vector<attr>  attributes;
  string        path;
};


// 3-   This function is in charge of parsing the line and saving the parts in the "doc",vector of nodes.
//      for nodes go up and see the decleration of node struct  
void line_parser(string &line, vector<node> &doc, vector<string> &tag_stack)
{
  // here I make a node
  node    n;

  string  token;

  // Here I change the string line to a stringstream and later I can us "cin" on it to get words
  stringstream ss(line);

  // * In the first step I check the tag_stack (a vector of strings) that saves opening tags are closed by their closing tags or not
  //   Definitely we assume that the input is semantically alright, means that opening tags are closing respectively
  //   If the second character of the line is '/', then the last member of stack pops out.
  if (line[1] == '/')
  {
    tag_stack.pop_back();
    return; // we don't go through because it is the closing tag and we dont want to parse the line.
  }

  //  If we passed over the conditional above, we want to get the first word of the line
  ss >> token;
  //  that it is the tag name and we save it in the node n cutting the '<' from its head
  n.tag_name = token.substr(1);
  //  Here we check if the last cahracter of the tagname is ">", we should remove it in case we have a tag name without attributes like <tag>...</tag>
  if (n.tag_name.back() == '>')
    n.tag_name.pop_back();

  //  Then we push the treamed tag name to the back of tag_stack. Why? because of the first step in this function --> *
  tag_stack.push_back(n.tag_name);

  //  The way I thought I can biuld the query of each node primarily, in the queries inputs, so that if a user asked a query, I can
  //  search for that string within paths of nodes!
  string path = "";
  for (int i = 0; i < tag_stack.size(); i++)
  {
    if (i) // this means from the second loop 
      path += ".";
    path += tag_stack[i];
  }
  n.path = path;

  // these are variables to save rest of the line that it follows the same pattern: <atrribute-name> <equal-sign> <value>
  string  attr_name, sign, value;
  while (ss >> attr_name >> sign >> value) // while this statement returns a truthy value
  {
    // make a attr, refer to ** on the top of the codes
    attr a;
    a.attr_name = attr_name;
    if (value.back() == '>')
      value.pop_back();
    value = value.substr(1, value.size() - 2);
    a.value = value;
    n.attributes.push_back(a);
  }

  //  At the end, I add the n we already constructed to the doc. now go the number 4
  doc.push_back(n);
}

int main()
{
    // These vars are declared here to use them later.
    // Absulutely I declared them after I thought I need a variable and the lifted them up here to have clean codes
    int             lines, queries;
    vector<node>    doc;
    string          line;
    vector<string>  tag_stack;
    string          query;

    // 1-  To get first two numbers from stdin (standard input / keyboard)
    //     I use this syntax to get two space-seprated numbers from the user input
    cin >> lines >> queries;
    // for the next function "getline" I have to say the programm ignores the next line charcter after those two numbers
    // for example:
    /*
       3 2
       <tag1 ...
       ...
     */
    // if we don't ignore we wil be given an empty line using getline()
    cin.ignore();
  
    // 2- To get the lines one by one and parse them into tokens
    //    Parsing is the process of spliting out a fragment into sections we need to use later 
    for (int i = 0; i < lines; i++)
    {
      getline(cin, line); // This function is a builtin function in c++
      // but this below function is one I make to parse the line, lets go up and see the definition of line_parser. |^|
      line_parser(line, doc, tag_stack);
    }

    //  4- To get queries line by line and seprate the path until ~ and the attibute name prepend by ~
    for (int i = 0; i < queries; i++)
    {
      getline(cin, query);
      
      // Find the position of '~'
      size_t tilde_pos = query.find('~');
      
      // To seprate the path and attribute name in the query
      string path, key;
      if (tilde_pos != string::npos) // if tilde posithin value is a truthy value
      {
        path = query.substr(0, tilde_pos); // everything before the ~
        key = query.substr(tilde_pos + 1); // ~ and rest
      } else {
        path = query;
        key = "";
      }
      
      // I need a flag that be set whenever we found the value and breaking the search process
      bool found = false;
  
      // Search for the query's value
      for (auto &n : doc)
      {
        if (n.path == path)
        {
          // first check for an empty value if a user did'nt privide a value after ~
          if (key.empty()) {
            // If no attribute specified, print "Not Found!"
            cout << "Not Found!" << endl;
            found = true;
            break;
          }
          // otherwise search for it the vecort of attributes
          for (attr &a : n.attributes) {
            if (a.attr_name == key) {
              cout << a.value << endl;
              found = true;
              break;
            }
          }
          // if the value is already found don't go further
          if (found)
            break;
        }
      }
      // If the process of searching is done ane our flag is already false, then we have'nt found the value for sure --> DONE!
      if (!found) {
        cout << "Not Found!" << endl;
      }
    }
    return 0;
}