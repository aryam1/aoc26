#include <fstream>
#include <string>
#include <print>

int main() {
  // Bring in file as a stream
  std::ifstream file("day2.txt");
  std::string line;
  std::getline(file, line);
  std::println("{}",line);
	//std::println("Part 1 {}, Part 2 {}", pt1, pt2);
  return 0;
}
