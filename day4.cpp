#include <format>
#include <fstream>
#include <print>
#include <string>
#include <vector>

int main() {
  // Load file as stream
  std::ifstream file("day4.txt");
  std::string code;
  int total1 = 0;
  int total2 = 0;

  std::vector<char> part2;

  // For each row of numbers
  while (std::getline(file, code)) {
    std::vector<char> v;
    // Push number string into digit vector, using char arithmetic
    for (char c : code) {
      v.push_back(c);
      part2.push_back(c);
    }

    for (size_t step = 1; step <= v.size(); ++step) {
      for (size_t ptr = 1; ptr <= step; ++ptr) {
        int letter = 0;
        for (size_t ind = ptr - 1; ind < v.size(); ind += step) {
          if (v[ind] == '?') continue;
          if (letter > 0 && v[ind] != letter) goto next_step1;
          letter = v[ind];
        }
      }
      total1 += step;
      break;
      next_step1:;
    }
  }

  for (size_t step = 1; step <= part2.size(); ++step) {
    for (size_t ptr = 1; ptr <= step; ++ptr) {
      int letter = 0;
      for (size_t ind = ptr - 1; ind < part2.size(); ind += step) {
        if (part2[ind] == '?') continue;
        if (letter > 0 && part2[ind] != letter) goto next_step2;
        letter = part2[ind];
      }
    }
    total2 += step;
    break;
    next_step2:;
  }

  std::println("Part 1: {} Part 2: {}", total1, total2);
  return 0;
}
