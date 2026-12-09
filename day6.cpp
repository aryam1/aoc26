#include <fstream>
#include <string>
#include <vector>
#include <print>
#include <array>
#include <utility>
#include <unordered_map>

int main() {
  std::ifstream file("day6.txt");
  std::string entry;
  std::vector<std::vector<int>> mat;
  std::unordered_map<int,std::vector<int>> edges;
  int total = 0;
  int total2 = 0;

  while (std::getline(file, entry)) {
    std::string key;
      for (char c : entry) {
        key+= c;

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
      }
    }
  }

  // gotta determine the grid size
  // then convert data to mapping of a node to what its connected to
  // then find the corners, they'll only have 2 connections
  // put a corner in the top left then build the top row
  // after a corner, choose another corner for top right
  // gotta find the nodes that connect these 2 corners
  // at least the only selection pool is nodes with 3 edges
  // think this can be done with bfs from top left diagoanlyl down
  // if a corner is known, just set it's neighbours as the adjacent ones
  // then step in between the adjacent cells and set that value
  // which can only be 1 thing
  // this allows you to set the next edge node
  // can either fill columnally or diagonally
  // for memory reasons might be better to fill horizontally though

  std::println("Part 1 {}, Part 2 {}", total, total+total2);
  return 0;
}

