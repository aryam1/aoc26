#include <fstream>
#include <string>
#include <vector>
#include <print>
#include <array>
#include <utility>
#include <unordered_map>
#include <unordered_set>
#include <ranges>
#include <string_view>
#include <cmath>

int main() {
  std::ifstream file("day6.txt");
  std::string entry;
  std::unordered_map<int,std::unordered_set<int>> edges;

  std::unordered_map<int,std::pair<int,int>> coords;

  while (std::getline(file, entry)) {
    auto split = std::ranges::views::split(entry,'-');
    auto it = split.begin();
    int key = std::stoi(std::string(std::string_view(*it)));
    ++it;
    auto values = std::string_view(*it);
    for (auto n : std::views::split(values,',')){
      int val = std::stoi(std::string(std::string_view(n)));
      edges[key].insert(val);
      edges[val].insert(key);
    }
  }
  size_t l = std::sqrt(edges.size());
  std::vector<std::vector<int>> grid(l, std::vector<int>(l));

  int curr;

  for (const auto &[k,v] : edges) if (v.size() == 2) {curr = k;break;}
  grid[0][0] = curr;
  auto it = edges[curr].begin();
  int n1 = *it;
  int n2 = *std::next(it);
  grid[0][1] = n1;
  grid[1][0] = n2;
  edges[n1].erase(curr);
  edges[n2].erase(curr);

  for (size_t x = 1; x < l; ++x){
    curr = grid[0][x];
    it = edges[curr].begin();
    n1 = *it;
    edges[n1].erase(curr);
    if (x == l -1) {
      grid[1][x] = n1;
      break;
    }
    n2 = *std::next(it);
    edges[n2].erase(curr);
    int bl = grid[1][x-1];
    if (edges[bl].contains(n1)){
      grid[1][x] = n1;
      grid[0][x+1] = n2;
    }
    else {
      grid[1][x] = n2;
      grid[0][x+1] = n1;
    }
  }

  for (size_t y = 1; y < l-1; ++y) {
    for (size_t x{0}; x < l; ++x){
      curr = grid[y][x];
      int nxt = (x == l -1) ? curr : grid[y][x+1]; //janky lil guard of getting right node when on edge
      edges[curr].erase(nxt);
      edges[nxt].erase(curr);
      it = edges[curr].begin();
      grid[y+1][x]=*it;
      edges[*it].erase(curr);
    }
  }

  for (auto [y, row] : std::views::enumerate(grid)){
    for (auto [x, val] : std::views::enumerate(row)) coords[val] = {x,y};
  }

  auto [x1, y1] = coords.at(1);
  auto [x2, y2] = coords.at(2026);

  int m = l/2;
  std::println("Part 1: {} Part 2: ({},{})", grid[m][m], x2 + 47 - x1, y2 + 30 - y1);
  
  return 0;
}

