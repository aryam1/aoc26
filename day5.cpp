#include <format>
#include <fstream>
#include <print>
#include <string>
#include <vector>
#include <unordered_set>
#include <queue>

int app(std::string op, int input) {
  int operand = op[1]-'0'; 
  return (input == 0) ? operand : std::stoi(std::format("{}{}",input,operand));
}

int mult(std::string op, int input) { 
  return input * (op[2]-'0');
}

int div(std::string op, int input) { 
  return input / (op[2]-'0');
}

int rep(std::string op, int input) {
  char find = op[1];
  char rpl = op[4];
  std::string str = std::to_string(input);
  for (size_t i = 0; i<str.size(); ++ i){
    if (str[i] == find) str[i] = rpl;
  }
  return std::stoi(str);
}

int oct(int input) { 
  return std::stoi(std::format("{:o}", input));
}

int bck(int input) { 
  return (input > 9) ? input/10 : 0;
}

int call(std::string op, int input){
  switch (op.length()){
    case 3: return app(op,input);
    case 4: return (op[1] == '*') ? mult(op,input) : div(op,input);
    case 5: return oct(input);
    case 6: return(op[1] == 'b') ? bck(input) : rep(op,input);
  }
  return 0;
}

int main() {
  // Load file as stream
  std::ifstream file("day5.txt");
  std::string operations;
  std::vector<std::string> choices;

  std::getline(file,operations);

  int l = 0,r = 0;

  while (l < operations.length()){
    while (operations[l] != '[') l++;
    while (operations[r] != ']') r++;
    choices.push_back(operations.substr(l,1+r-l));
    l = ++r;
  }

  std::unordered_set<int> outputs1;
  int start{0};
  for (auto x:choices){
    for (auto y:choices){
      for (auto z:choices){
        outputs1.insert(call(z,call(y,(call(x,start)))));
      }
    }
  }
  int total1 = 0, total2 = 0;
  for (auto i:outputs1) total1+=i;
  std::queue<int> q;
  q.push(0);


  std::unordered_set<int> outputs2;
  while (q.size()> 0){
    int num = q.front();
    q.pop();
    outputs2.insert(num);
    for (auto x:choices){
      int out = call(x,num);
      if ((out < 10000) && (!outputs2.contains(out))) q.push(out);
    }
  }
  for (auto i:outputs2) total2+=i;
  
  std::println("Part 1: {} Part 2: {}", total1, total2);
  return 0;
}

