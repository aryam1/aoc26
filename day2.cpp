#include <fstream>
#include <string>
#include <print>
#include <unordered_map>
#include <array>

int main() {
  // Bring in file as a stream
  std::ifstream file("day2.txt");
  std::string line;
  std::getline(file, line);
  std::unordered_map<char,int> letters = {
    {'r',0},
    {'o',1},
    {'y',2},
    {'g',3},
    {'b',4},
    {'v',5}
  };
  std::unordered_map<char,int> count = {
    {'r',0},
    {'o',0},
    {'y',0},
    {'g',0},
    {'b',0},
    {'v',0}
  };

  int curr{0};
  int steps{0};

  for (auto c:line) {
    int next = letters[c];
    count[c]++;
    int diff = (next <= curr) ? next + 6 - curr : next - curr;
    steps += diff;
    curr = next;
  }
  
  // optimal  is each colour is sequential, so 6x count of each, then to go from end of a run to the next 
  std::array<char,6> order{'r','v','b','g','y','o'};
  int ptr{0};
  int distance{6};
  int steps2{0};
  while (ptr < 6) {
    if (count[order[ptr]] > 0){
      steps2+=distance;
      steps2+= (count[order[ptr]]-1)*6;
      count[order[ptr]] = 0;
      distance = 5;
    }
    else distance--;
    ptr++;
  }

	std::println("Part 1 {}, Part 2 {}", steps, steps2);
  return 0;
}
