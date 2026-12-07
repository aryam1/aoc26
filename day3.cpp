#include <fstream>
#include <string>
#include <vector>
#include <print>
#include <array>
#include <utility>

int main() {
  std::ifstream file("day3.txt");
  std::string row;
  std::vector<std::vector<int>> mat;
  int total = 0;
  int total2 = 0;

// Construct matrix, converting from & and . to 0 and -1 vectors
  while (std::getline(file, row)) {
    std::vector<int> r{};
      for (char c : row) {
        if (c =='.') r.push_back(0);
        if (c =='#') r.push_back(1);
      }
      mat.push_back(r);
  }
  
  int xbound = mat[0].size();
  int ybound = mat.size();


  auto on = [&](std::pair<int,int> p) {
    auto [r, c] = p;
    return r >= 0 && r < ybound && c >= 0 && c < xbound && mat[r][c] == 1;
  };

  for (int y = 0; y < ybound; ++y){
    for (int x = 0; x < xbound; ++x){
      if (mat[y][x] == 1){
        for (int corner = 1;  x+corner < xbound; ++corner){
          if (
              (mat[y][x+corner] == 1) && (y+corner < ybound) && 
              (mat[y+corner][x] == 1) && (mat[y+corner][x+corner] == 1)
              ) { total++;}
        }
        for (int corner = 1; corner < xbound*2; ++corner){

          int dx = corner - 1;
          int dy = 1;
          std::pair<int,int> tl{y,x};
          while (dx > 0){
            std::pair<int,int> tr{y+dy,x+dx};
            std::pair<int,int> br{y+dy+dx,x+dx-dy};
            std::pair<int,int> bl{y+dx,x-dy};

            if (on(tr) && on(br) && on(bl)) total2++;

            dx -=1;
            dy += 1;
          }

        }
        // Rotated scans
        // for each point, expand a line out,
        // every step of the line, do a counter clockwise circular scan
        // sweeping the top right corner with a dx and dy
        // dx is originally the line step, then as it decrements dy increments
        // when dx goes negative dy has to decrement too
        // so dyy is 1* sign of dx
        // when dx or dy are 0, those are the axis aligned squares, 
        // only dy = 0 dx = n is valid to avoid overcounting
        // when scanning, construct the coords first, then check if they're in bounds
        // then check if they're #
      }
    }
  }

  std::println("Part 1 {}, Part 2 {}", total, total+total2);
  return 0;
}
